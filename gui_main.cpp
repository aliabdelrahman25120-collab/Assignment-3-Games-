#include <QApplication>
#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPoint>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <cctype>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "DiamondTTT.h"
#include "FiveByFive_Game.h"
#include "FourByFourTTT.h"
#include "FourInARow_Game.h"
#include "InfinityTTT.h"
#include "MemoryTTT.h"
#include "MisereTTT.h"
#include "NumericalGame.h"
#include "PyramidTTT.h"
#include "SUS_Game.h"
#include "WordTicTacToe_Game.h"

enum class GameKind
{
    Numerical,
    Memory,
    SUS,
    FourInARow,
    FourByFour,
    Pyramid,
    Infinity,
    Diamond,
    FiveByFive,
    Misere,
    WordTTT
};

class IGameSession
{
public:
    virtual ~IGameSession() = default;
    virtual bgf::GameStatus status() const = 0;
    virtual std::string statusMessage() const = 0;
    virtual std::string currentPlayerLabel() const = 0;
    virtual bool isCurrentPlayerHuman() const = 0;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual QString cellText(int r, int c) const = 0;
    virtual bool isBlockedCell(int r, int c) const = 0;
    virtual bool stepAI() = 0;
    virtual bool handleCellClick(int r, int c, int selectedNum, char selectedChar, std::string &feedback) = 0;
    virtual std::optional<QPoint> selectedOrigin() const { return std::nullopt; }
    virtual std::set<int> usedNumbers() const { return {}; }
    virtual bool isPlayer1Turn() const = 0;
};

template <typename BoardType>
class CharGameSession : public IGameSession
{
private:
    GameKind kind;
    std::shared_ptr<BoardType> board;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    std::optional<QPoint> origin;

public:
    CharGameSession(GameKind k, bool p1AI, bool p2AI)
        : kind(k), board(std::make_shared<BoardType>())
    {
        char s1 = (kind == GameKind::SUS) ? 'S' : 'X';
        char s2 = (kind == GameKind::SUS) ? 'U' : 'O';

        std::shared_ptr<bgf::Player<char>> p1 = p1AI
                                                    ? std::make_shared<bgf::RandomPlayer<char>>("Player 1 (AI)", s1)
                                                    : std::make_shared<bgf::Player<char>>("Player 1", s1, bgf::PlayerType::HUMAN);

        std::shared_ptr<bgf::Player<char>> p2 = p2AI
                                                    ? std::make_shared<bgf::RandomPlayer<char>>("Player 2 (AI)", s2)
                                                    : std::make_shared<bgf::Player<char>>("Player 2", s2, bgf::PlayerType::HUMAN);

        engine = std::make_unique<bgf::GameEngine<char>>(
            board, std::array<std::shared_ptr<bgf::Player<char>>, 2>{p1, p2}, nullptr);
    }

    bgf::GameStatus status() const override { return engine->get_status(); }
    std::string statusMessage() const override { return engine->get_status_message(); }

    std::string currentPlayerLabel() const override
    {
        const auto &p = engine->get_current_player();
        if (kind == GameKind::WordTTT)
        {
            return p.get_name() + " (Pick a letter A-Z)";
        }
        return p.get_name() + " [" + std::string(1, p.get_symbol()) + "]";
    }

    bool isCurrentPlayerHuman() const override
    {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    QString cellText(int r, int c) const override
    {
        char ch = board->get_display_matrix()[r][c];
        return (ch == ' ' || ch == '#') ? "" : QString(QChar(ch));
    }

    bool isBlockedCell(int r, int c) const override
    {
        return board->get_display_matrix()[r][c] == '#';
    }

    bool stepAI() override { return engine->step_ai(); }

    std::optional<QPoint> selectedOrigin() const override { return origin; }

    bool isPlayer1Turn() const override
    {
        char s1 = (kind == GameKind::SUS) ? 'S' : 'X';
        return engine->get_current_player().get_symbol() == s1;
    }

    bool handleCellClick(int r, int c, int, char selectedChar, std::string &feedback) override
    {
        char sym = engine->get_current_player().get_symbol();

        if (kind == GameKind::FourByFour)
        {
            const auto &mat = board->get_board_matrix();
            if (!origin)
            {
                if (mat[r][c] == sym)
                {
                    origin = QPoint(r, c);
                    feedback = "Piece selected. Click an adjacent empty cell to move.";
                }
                else
                {
                    feedback = "Click one of your own '" + std::string(1, sym) + "' pieces first.";
                }
                return false;
            }
            else
            {
                if (mat[r][c] == sym)
                {
                    origin = QPoint(r, c);
                    feedback = "Selection changed. Click an adjacent empty cell.";
                    return false;
                }
                if (engine->submit_move(bgf::Move<char>(r, c, sym, origin->x(), origin->y())))
                {
                    origin.reset();
                    return true;
                }
                feedback = "Invalid move! Move 1 step up/down/left/right to an empty cell.";
                return false;
            }
        }

        if (kind == GameKind::FourInARow)
        {
            if (engine->submit_move(bgf::Move<char>(0, c, sym)))
                return true;
            feedback = "Column is full! Choose another column.";
            return false;
        }

        if (kind == GameKind::WordTTT)
        {
            if (!std::isalpha(static_cast<unsigned char>(selectedChar)))
            {
                feedback = "Type a letter (A-Z) in the box above first!";
                return false;
            }
            if (engine->submit_move(bgf::Move<char>(r, c, selectedChar)))
                return true;
            feedback = "Cell already occupied!";
            return false;
        }

        if (engine->submit_move(bgf::Move<char>(r, c, sym)))
            return true;
        feedback = "Invalid cell! Choose an empty cell.";
        return false;
    }
};

class NumericalGameSession : public IGameSession
{
private:
    std::shared_ptr<NumericalBoard> board;
    std::unique_ptr<bgf::GameEngine<int>> engine;

public:
    NumericalGameSession(bool p1AI, bool p2AI)
        : board(std::make_shared<NumericalBoard>())
    {
        std::shared_ptr<bgf::Player<int>> p1 = p1AI
                                                   ? std::make_shared<bgf::RandomPlayer<int>>("Player 1 (AI - Odd)", 1)
                                                   : std::make_shared<bgf::Player<int>>("Player 1 (Odd)", 1, bgf::PlayerType::HUMAN);

        std::shared_ptr<bgf::Player<int>> p2 = p2AI
                                                   ? std::make_shared<bgf::RandomPlayer<int>>("Player 2 (AI - Even)", 2)
                                                   : std::make_shared<bgf::Player<int>>("Player 2 (Even)", 2, bgf::PlayerType::HUMAN);

        engine = std::make_unique<bgf::GameEngine<int>>(
            board, std::array<std::shared_ptr<bgf::Player<int>>, 2>{p1, p2}, nullptr);
    }

    bgf::GameStatus status() const override { return engine->get_status(); }
    std::string statusMessage() const override { return engine->get_status_message(); }

    std::string currentPlayerLabel() const override
    {
        return engine->get_current_player().get_name();
    }

    bool isCurrentPlayerHuman() const override
    {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    QString cellText(int r, int c) const override
    {
        int val = board->get_cell(r, c);
        return (val == 0) ? "" : QString::number(val);
    }

    bool isBlockedCell(int, int) const override { return false; }
    bool stepAI() override { return engine->step_ai(); }

    bool isPlayer1Turn() const override
    {
        return engine->get_current_player().get_symbol() == 1;
    }

    std::set<int> usedNumbers() const override
    {
        std::set<int> used;
        const auto &mat = board->get_board_matrix();
        for (const auto &row : mat)
        {
            for (int v : row)
            {
                if (v != 0)
                    used.insert(v);
            }
        }
        return used;
    }

    bool handleCellClick(int r, int c, int selectedNum, char, std::string &feedback) override
    {
        if (selectedNum < 1 || selectedNum > 9)
        {
            feedback = "Select a valid number button above first!";
            return false;
        }
        if (engine->submit_move(bgf::Move<int>(r, c, selectedNum)))
            return true;
        feedback = "Invalid move! Check that the cell is empty and number matches your parity.";
        return false;
    }
};

class ArcadeWindow : public QMainWindow
{
private:
    QComboBox *gameCombo;
    QComboBox *p1Combo;
    QComboBox *p2Combo;
    QPushButton *startBtn;

    QLabel *ruleLabel;
    QLabel *statusLabel;

    QWidget *numBar;
    std::vector<QPushButton *> numButtons;
    int selectedNumber = -1;

    QWidget *wordBar;
    QLineEdit *letterInput;

    QWidget *boardContainer;
    QGridLayout *boardLayout;
    std::vector<std::vector<QPushButton *>> cellButtons;

    std::unique_ptr<IGameSession> session;
    QTimer *aiTimer;

    GameKind currentKind() const
    {
        return static_cast<GameKind>(gameCombo->currentIndex());
    }

    QString gameRuleText(GameKind k) const
    {
        switch (k)
        {
        case GameKind::Numerical:
            return "Rule: Player 1 uses Odds (1,3,5,7,9), Player 2 uses Evens (2,4,6,8). First line summing to 15 wins.";
        case GameKind::Memory:
            return "Rule: Played marks are hidden as '#'. Remember positions to get 3-in-a-row!";
        case GameKind::SUS:
            return "Rule: Player 1 places 'S', Player 2 places 'U'. Form 'S-U-S' sequences!";
        case GameKind::FourInARow:
            return "Rule: Click any column to drop your piece to the lowest available row. Connect 4 to win.";
        case GameKind::FourByFour:
            return "Rule: Click one of your pieces, then click an adjacent empty square to move. Connect 3 to win.";
        case GameKind::Pyramid:
            return "Rule: Get 3-in-a-row horizontally, vertically, or diagonally on the pyramid.";
        case GameKind::Infinity:
            return "Rule: Max 3 pieces per player on board—your oldest piece vanishes on your 4th move!";
        case GameKind::Diamond:
            return "Rule: Simultaneously form a line of 4 AND a line of 3 in two different directions!";
        case GameKind::FiveByFive:
            return "Rule: Play 24 moves total. Whoever forms more 3-in-a-row sequences wins!";
        case GameKind::Misere:
            return "Rule: Reverse Tic-Tac-Toe! Avoid making 3-in-a-row—forming a line loses the game.";
        case GameKind::WordTTT:
            return "Rule: Type a letter (A-Z) and click a cell. First to form a valid 3-letter English word wins!";
        }
        return "";
    }

    void startNewGame()
    {
        aiTimer->stop();
        selectedNumber = -1;
        letterInput->clear();

        GameKind k = currentKind();
        bool p1AI = (p1Combo->currentIndex() == 1);
        bool p2AI = (p2Combo->currentIndex() == 1);

        switch (k)
        {
        case GameKind::Numerical:
            session = std::make_unique<NumericalGameSession>(p1AI, p2AI);
            break;
        case GameKind::Memory:
            session = std::make_unique<CharGameSession<bgf::MemoryTTT_Board>>(k, p1AI, p2AI);
            break;
        case GameKind::SUS:
            session = std::make_unique<CharGameSession<SUSBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::FourInARow:
            session = std::make_unique<CharGameSession<FourInARowBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::FourByFour:
            session = std::make_unique<CharGameSession<FourByFourBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::Pyramid:
            session = std::make_unique<CharGameSession<PyramidBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::Infinity:
            session = std::make_unique<CharGameSession<InfinityBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::Diamond:
            session = std::make_unique<CharGameSession<DiamondBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::FiveByFive:
            session = std::make_unique<CharGameSession<FiveByFiveBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::Misere:
            session = std::make_unique<CharGameSession<MisereBoard>>(k, p1AI, p2AI);
            break;
        case GameKind::WordTTT:
            session = std::make_unique<CharGameSession<WordTicTacToeBoard>>(k, p1AI, p2AI);
            break;
        }

        ruleLabel->setText(gameRuleText(k));
        numBar->setVisible(k == GameKind::Numerical);
        wordBar->setVisible(k == GameKind::WordTTT);

        rebuildGrid();
        refreshUI();
        scheduleAIIfNeeded();
    }

    void rebuildGrid()
    {
        QLayoutItem *item;
        while ((item = boardLayout->takeAt(0)) != nullptr)
        {
            delete item->widget();
            delete item;
        }
        cellButtons.clear();

        int R = session->rows();
        int C = session->cols();
        int btnSize = (R >= 6 || C >= 7) ? 58 : 74;

        cellButtons.resize(R, std::vector<QPushButton *>(C, nullptr));

        for (int r = 0; r < R; ++r)
        {
            for (int c = 0; c < C; ++c)
            {
                auto *btn = new QPushButton(boardContainer);
                btn->setFixedSize(btnSize, btnSize);
                btn->setCursor(Qt::PointingHandCursor);

                if (session->isBlockedCell(r, c))
                {
                    btn->setEnabled(false);
                    btn->setStyleSheet("background: transparent; border: none;");
                }
                else
                {
                    connect(btn, &QPushButton::clicked, this, [this, r, c]()
                            { onCellClicked(r, c); });
                }

                boardLayout->addWidget(btn, r, c);
                cellButtons[r][c] = btn;
            }
        }
    }

    void onCellClicked(int r, int c)
    {
        if (!session || session->status() != bgf::GameStatus::IN_PROGRESS)
            return;
        if (!session->isCurrentPlayerHuman())
            return;

        char ch = 0;
        QString txt = letterInput->text().trimmed();
        if (!txt.isEmpty())
        {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(txt[0].toLatin1())));
        }

        std::string feedback;
        if (session->handleCellClick(r, c, selectedNumber, ch, feedback))
        {
            selectedNumber = -1;
            letterInput->clear();
            refreshUI();
            scheduleAIIfNeeded();
        }
        else
        {
            refreshUI();
            if (!feedback.empty())
            {
                statusLabel->setText(QString::fromStdString(feedback));
            }
        }
    }

    void scheduleAIIfNeeded()
    {
        if (session && session->status() == bgf::GameStatus::IN_PROGRESS && !session->isCurrentPlayerHuman())
        {
            aiTimer->start(350);
        }
    }

    void refreshUI()
    {
        if (!session)
            return;

        int R = session->rows();
        int C = session->cols();
        auto origin = session->selectedOrigin();
        bool gameOver = (session->status() != bgf::GameStatus::IN_PROGRESS);

        for (int r = 0; r < R; ++r)
        {
            for (int c = 0; c < C; ++c)
            {
                if (session->isBlockedCell(r, c))
                    continue;

                QPushButton *btn = cellButtons[r][c];
                QString val = session->cellText(r, c);
                btn->setText(val);

                QString textColor = "#cdd6f4";
                if (val == "X" || val == "S")
                    textColor = "#89b4fa";
                else if (val == "O" || val == "U")
                    textColor = "#f38ba8";
                else if (val == "#")
                    textColor = "#a6adc8";

                QString border = "2px solid #45475a";
                QString bg = "#313244";
                if (origin && origin->x() == r && origin->y() == c)
                {
                    border = "3px solid #f9e2af";
                    bg = "#45475a";
                }

                btn->setStyleSheet(QString(
                                       "QPushButton { background-color: %1; color: %2; border: %3; "
                                       "border-radius: 10px; font-size: 22px; font-weight: bold; }"
                                       "QPushButton:hover { background-color: #45475a; }")
                                       .arg(bg, textColor, border));
            }
        }

        if (currentKind() == GameKind::Numerical)
        {
            auto used = session->usedNumbers();
            bool p1Turn = session->isPlayer1Turn();
            for (int num = 1; num <= 9; ++num)
            {
                QPushButton *nb = numButtons[num - 1];
                bool rightParity = p1Turn ? (num % 2 == 1) : (num % 2 == 0);
                bool available = !gameOver && session->isCurrentPlayerHuman() && rightParity && (used.count(num) == 0);
                nb->setEnabled(available);

                if (selectedNumber == num && available)
                {
                    nb->setStyleSheet("background-color: #f9e2af; color: #1e1e2e; font-weight: bold; border-radius: 6px;");
                }
                else if (available)
                {
                    nb->setStyleSheet("background-color: #313244; color: #cdd6f4; font-weight: bold; border-radius: 6px;");
                }
                else
                {
                    nb->setStyleSheet("background-color: #181825; color: #585b70; border-radius: 6px;");
                }
            }
        }

        if (gameOver)
        {
            statusLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #a6e3a1; padding: 6px;");
            statusLabel->setText("Game Over: " + QString::fromStdString(session->statusMessage()));
        }
        else
        {
            statusLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #f9e2af; padding: 6px;");
            statusLabel->setText("Turn: " + QString::fromStdString(session->currentPlayerLabel()));
        }
    }

public:
    ArcadeWindow()
    {
        setWindowTitle("FCAI Board Game Arcade (CS213 - Qt GUI)");
        setMinimumSize(680, 660);
        setStyleSheet("QMainWindow, QWidget { background-color: #1e1e2e; color: #cdd6f4; font-family: 'Segoe UI'; }");

        auto *central = new QWidget(this);
        auto *mainLayout = new QVBoxLayout(central);
        mainLayout->setSpacing(12);
        mainLayout->setContentsMargins(18, 18, 18, 18);

        auto *topBar = new QHBoxLayout();
        gameCombo = new QComboBox();
        gameCombo->addItems({"1. Numerical Tic-Tac-Toe",
                             "2. Memory Tic-Tac-Toe",
                             "3. SUS Game",
                             "4. Four-in-a-Row",
                             "5. 4x4 Tic-Tac-Toe",
                             "6. Pyramid Tic-Tac-Toe",
                             "7. Infinity Tic-Tac-Toe",
                             "8. Diamond Tic-Tac-Toe",
                             "9. 5x5 Tic-Tac-Toe",
                             "10. Misere Tic-Tac-Toe",
                             "11. Word Tic-Tac-Toe"});
        gameCombo->setStyleSheet("padding: 6px; background: #313244; border-radius: 6px; font-size: 14px;");

        p1Combo = new QComboBox();
        p1Combo->addItems({"P1: Human", "P1: Random AI"});
        p1Combo->setStyleSheet("padding: 6px; background: #313244; border-radius: 6px; font-size: 13px;");

        p2Combo = new QComboBox();
        p2Combo->addItems({"P2: Human", "P2: Random AI"});
        p2Combo->setStyleSheet("padding: 6px; background: #313244; border-radius: 6px; font-size: 13px;");

        startBtn = new QPushButton("Start / Reset");
        startBtn->setCursor(Qt::PointingHandCursor);
        startBtn->setStyleSheet("padding: 7px 14px; background: #89b4fa; color: #1e1e2e; font-weight: bold; border-radius: 6px;");

        topBar->addWidget(gameCombo, 3);
        topBar->addWidget(p1Combo, 1);
        topBar->addWidget(p2Combo, 1);
        topBar->addWidget(startBtn, 1);
        mainLayout->addLayout(topBar);

        ruleLabel = new QLabel();
        ruleLabel->setWordWrap(true);
        ruleLabel->setAlignment(Qt::AlignCenter);
        ruleLabel->setStyleSheet("color: #bac2de; font-size: 13px; background: #181825; padding: 8px; border-radius: 8px;");
        mainLayout->addWidget(ruleLabel);

        statusLabel = new QLabel();
        statusLabel->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(statusLabel);

        numBar = new QWidget();
        auto *numLayout = new QHBoxLayout(numBar);
        numLayout->setContentsMargins(0, 0, 0, 0);
        numLayout->addWidget(new QLabel("Pick Number:"));
        for (int i = 1; i <= 9; ++i)
        {
            auto *nb = new QPushButton(QString::number(i));
            nb->setFixedSize(36, 36);
            nb->setCursor(Qt::PointingHandCursor);
            connect(nb, &QPushButton::clicked, this, [this, i]()
                    {
                selectedNumber = i;
                refreshUI(); });
            numLayout->addWidget(nb);
            numButtons.push_back(nb);
        }
        numLayout->addStretch();
        mainLayout->addWidget(numBar, 0, Qt::AlignCenter);

        wordBar = new QWidget();
        auto *wordLayout = new QHBoxLayout(wordBar);
        wordLayout->setContentsMargins(0, 0, 0, 0);
        wordLayout->addWidget(new QLabel("Enter Letter (A-Z):"));
        letterInput = new QLineEdit();
        letterInput->setMaxLength(1);
        letterInput->setFixedWidth(48);
        letterInput->setAlignment(Qt::AlignCenter);
        letterInput->setStyleSheet("font-size: 18px; font-weight: bold; background: #313244; border: 2px solid #89b4fa; border-radius: 6px; padding: 4px;");
        wordLayout->addWidget(letterInput);
        mainLayout->addWidget(wordBar, 0, Qt::AlignCenter);

        boardContainer = new QWidget();
        boardLayout = new QGridLayout(boardContainer);
        boardLayout->setSpacing(8);
        mainLayout->addWidget(boardContainer, 1, Qt::AlignCenter);

        setCentralWidget(central);

        aiTimer = new QTimer(this);
        aiTimer->setSingleShot(true);
        connect(aiTimer, &QTimer::timeout, this, [this]()
                {
            if (session && session->stepAI()) {
                refreshUI();
                scheduleAIIfNeeded();
            } });

        connect(startBtn, &QPushButton::clicked, this, &ArcadeWindow::startNewGame);
        connect(gameCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ArcadeWindow::startNewGame);

        startNewGame();
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ArcadeWindow window;
    window.show();
    return app.exec();
}