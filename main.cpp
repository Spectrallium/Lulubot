#include <iostream>
#include <chrono>
#include <atomic>
#include <thread>
#include <mutex>
#include <string>

#include "chess.hpp"
#include "book.hpp"

using namespace chess;

int evaluate(const Board &board)
{
    // piece values from pesto
    constexpr int PIECE_VALUES_MG[6] = {
        82,
        337,
        365,
        477,
        1025,
        0};
    constexpr int PIECE_VALUES_EG[6] = {
        94,
        281,
        297,
        512,
        936,
        0};
    constexpr int PHASE[6] = {
        0,
        1,
        1,
        2,
        4,
        0};
    // piece square tables from pesto
    static constexpr int PST_MG[6][64] = {
        {
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            98,
            134,
            61,
            95,
            68,
            126,
            34,
            -11,
            -6,
            7,
            26,
            31,
            65,
            56,
            25,
            -20,
            -14,
            13,
            6,
            21,
            23,
            12,
            17,
            -23,
            -27,
            -2,
            -5,
            12,
            17,
            6,
            10,
            -25,
            -26,
            -4,
            -4,
            -10,
            3,
            3,
            33,
            -12,
            -35,
            -1,
            -20,
            -23,
            -15,
            24,
            38,
            -22,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
        },
        {
            -167,
            -89,
            -34,
            -49,
            61,
            -97,
            -15,
            -107,
            -73,
            -41,
            72,
            36,
            23,
            62,
            7,
            -17,
            -47,
            60,
            37,
            65,
            84,
            129,
            73,
            44,
            -9,
            17,
            19,
            53,
            37,
            69,
            18,
            22,
            -13,
            4,
            16,
            13,
            28,
            19,
            21,
            -8,
            -23,
            -9,
            12,
            10,
            19,
            17,
            25,
            -16,
            -29,
            -53,
            -12,
            -3,
            -1,
            18,
            -14,
            -19,
            -105,
            -21,
            -58,
            -33,
            -17,
            -28,
            -19,
            -23,
        },
        {
            -29,
            4,
            -82,
            -37,
            -25,
            -42,
            7,
            -8,
            -26,
            16,
            -18,
            -13,
            30,
            59,
            18,
            -47,
            -16,
            37,
            43,
            40,
            35,
            50,
            37,
            -2,
            -4,
            5,
            19,
            50,
            37,
            37,
            7,
            -2,
            -6,
            13,
            13,
            26,
            34,
            12,
            10,
            4,
            0,
            15,
            15,
            15,
            14,
            27,
            18,
            10,
            4,
            15,
            16,
            0,
            7,
            21,
            33,
            1,
            -33,
            -3,
            -14,
            -21,
            -13,
            -12,
            -39,
            -21,
        },
        {
            32,
            42,
            32,
            51,
            63,
            9,
            31,
            43,
            27,
            32,
            58,
            62,
            80,
            67,
            26,
            44,
            -5,
            19,
            26,
            36,
            17,
            45,
            61,
            16,
            -24,
            -11,
            7,
            26,
            24,
            35,
            -8,
            -20,
            -36,
            -26,
            -12,
            -1,
            9,
            -7,
            6,
            -23,
            -45,
            -25,
            -16,
            -17,
            3,
            0,
            -5,
            -33,
            -44,
            -16,
            -20,
            -9,
            -1,
            11,
            -6,
            -71,
            -19,
            -13,
            1,
            17,
            16,
            7,
            -37,
            -26,
        },
        {
            -28,
            0,
            29,
            12,
            59,
            44,
            43,
            45,
            -24,
            -39,
            -5,
            1,
            -16,
            57,
            28,
            54,
            -13,
            -17,
            7,
            8,
            29,
            56,
            47,
            57,
            -27,
            -27,
            -16,
            -16,
            -1,
            17,
            -2,
            1,
            -9,
            -26,
            -9,
            -10,
            -2,
            -4,
            3,
            -3,
            -14,
            2,
            -11,
            -2,
            -5,
            2,
            14,
            5,
            -35,
            -8,
            11,
            2,
            8,
            15,
            -3,
            1,
            -1,
            -18,
            -9,
            10,
            -15,
            -25,
            -31,
            -50,
        },
        {
            -65,
            23,
            16,
            -15,
            -56,
            -34,
            2,
            13,
            29,
            -1,
            -20,
            -7,
            -8,
            -4,
            -38,
            -29,
            -9,
            24,
            2,
            -16,
            -20,
            6,
            22,
            -22,
            -17,
            -20,
            -12,
            -27,
            -30,
            -25,
            -14,
            -36,
            -49,
            -1,
            -27,
            -39,
            -46,
            -44,
            -33,
            -51,
            -14,
            -14,
            -22,
            -46,
            -44,
            -30,
            -15,
            -27,
            1,
            7,
            -8,
            -64,
            -43,
            -16,
            9,
            8,
            -15,
            36,
            12,
            -54,
            8,
            -28,
            24,
            14,
        }};
    static constexpr int PST_EG[6][64] = {
        {
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            178,
            173,
            158,
            134,
            147,
            132,
            165,
            187,
            94,
            100,
            85,
            67,
            56,
            53,
            82,
            84,
            32,
            24,
            13,
            5,
            -2,
            4,
            17,
            17,
            13,
            9,
            -3,
            -7,
            -7,
            -8,
            3,
            -1,
            4,
            7,
            -6,
            1,
            0,
            -5,
            -1,
            -8,
            13,
            8,
            8,
            10,
            13,
            0,
            2,
            -7,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
        },
        {
            -58,
            -38,
            -13,
            -28,
            -31,
            -27,
            -63,
            -99,
            -25,
            -8,
            -25,
            -2,
            -9,
            -25,
            -24,
            -52,
            -24,
            -20,
            10,
            9,
            -1,
            -9,
            -19,
            -41,
            -17,
            3,
            22,
            22,
            22,
            11,
            8,
            -18,
            -18,
            -6,
            16,
            25,
            16,
            17,
            4,
            -18,
            -23,
            -3,
            -1,
            15,
            10,
            -3,
            -20,
            -22,
            -42,
            -20,
            -10,
            -5,
            -2,
            -20,
            -23,
            -44,
            -29,
            -51,
            -23,
            -15,
            -22,
            -18,
            -50,
            -64,
        },
        {
            -14,
            -21,
            -11,
            -8,
            -7,
            -9,
            -17,
            -24,
            -8,
            -4,
            7,
            -12,
            -3,
            -13,
            -4,
            -14,
            2,
            -8,
            0,
            -1,
            -2,
            6,
            0,
            4,
            -3,
            9,
            12,
            9,
            14,
            10,
            3,
            2,
            -6,
            3,
            13,
            19,
            7,
            10,
            -3,
            -9,
            -12,
            -3,
            8,
            10,
            13,
            3,
            -7,
            -15,
            -14,
            -18,
            -7,
            -1,
            4,
            -9,
            -15,
            -27,
            -23,
            -9,
            -23,
            -5,
            -9,
            -16,
            -5,
            -17,
        },
        {
            13,
            10,
            18,
            15,
            12,
            12,
            8,
            5,
            11,
            13,
            13,
            11,
            -3,
            3,
            8,
            3,
            7,
            7,
            7,
            5,
            4,
            -3,
            -5,
            -3,
            4,
            3,
            13,
            1,
            2,
            1,
            -1,
            2,
            3,
            5,
            8,
            4,
            -5,
            -6,
            -8,
            -11,
            -4,
            0,
            -5,
            -1,
            -7,
            -12,
            -8,
            -16,
            -6,
            -6,
            0,
            2,
            -9,
            -9,
            -11,
            -3,
            -9,
            2,
            3,
            -1,
            -5,
            -13,
            4,
            -20,
        },
        {
            -9,
            22,
            22,
            27,
            27,
            19,
            10,
            20,
            -17,
            20,
            32,
            41,
            58,
            25,
            30,
            0,
            -20,
            6,
            9,
            49,
            47,
            35,
            19,
            9,
            3,
            22,
            24,
            45,
            57,
            40,
            57,
            36,
            -18,
            28,
            19,
            47,
            31,
            34,
            39,
            23,
            -16,
            -27,
            15,
            6,
            9,
            17,
            10,
            5,
            -22,
            -23,
            -30,
            -16,
            -16,
            -23,
            -36,
            -32,
            -33,
            -28,
            -22,
            -43,
            -5,
            -32,
            -20,
            -41,
        },
        {-74,
         -35,
         -18,
         -18,
         -11,
         15,
         4,
         -17,
         -12,
         17,
         14,
         17,
         17,
         38,
         23,
         11,
         10,
         17,
         23,
         15,
         20,
         45,
         44,
         13,
         -8,
         22,
         24,
         27,
         26,
         33,
         26,
         3,
         -18,
         -4,
         21,
         24,
         27,
         23,
         9,
         -11,
         -19,
         -3,
         11,
         21,
         23,
         16,
         7,
         -9,
         -27,
         -11,
         4,
         13,
         14,
         4,
         -5,
         -17,
         -53,
         -34,
         -21,
         -11,
         -28,
         -14,
         -24,
         -43}};

    int mg = 0, eg = 0, phase = 0;
    static const PieceType PIECE_TYPES[6] = {
        PieceType::PAWN,
        PieceType::KNIGHT,
        PieceType::BISHOP,
        PieceType::ROOK,
        PieceType::QUEEN,
        PieceType::KING};
    for (int i = 0; i < 6; i++) // material
    {
        Bitboard white = board.pieces(PIECE_TYPES[i], Color::WHITE);
        while (white)
        {
            auto sq = white.pop();
            mg += PIECE_VALUES_MG[i] + PST_MG[i][sq ^ 56];
            eg += PIECE_VALUES_EG[i] + PST_EG[i][sq ^ 56];
            phase += PHASE[i];
        }
        Bitboard black = board.pieces(PIECE_TYPES[i], Color::BLACK);
        while (black)
        {
            auto sq = black.pop();
            mg -= PIECE_VALUES_MG[i] + PST_MG[i][sq];
            eg -= PIECE_VALUES_EG[i] + PST_EG[i][sq];
            phase += PHASE[i];
        }
    }
    if (board.pieces(PieceType::BISHOP, Color::WHITE).count() >= 2)
    { // white bishop pair
        mg += 30;
        eg += 50;
    }
    if (board.pieces(PieceType::BISHOP, Color::BLACK).count() >= 2)
    { // black bishop pair
        mg -= 30;
        eg -= 50;
    }
    phase = std::min(phase, 24);
    return ((mg * phase) + (eg * (24 - phase))) / 24;
}
int relativeEvaluate(const Board &board)
{
    Color color = board.sideToMove();
    if (color == Color::WHITE)
    {
        return evaluate(board);
    }
    else
    {
        return -evaluate(board);
    }
}
constexpr int INF = 40000;
constexpr int MATE = 32000;
constexpr int MAXPLY = 128;
enum TTBound : uint8_t
{
    BOUND_UPPER = 1,
    BOUND_LOWER = 2,
    BOUND_EXACT = 3
};
constexpr int TT_ADJUST_MIN = MATE - MAXPLY;
inline int scoreToTT(int s, int ply)
{
    return s >= TT_ADJUST_MIN ? s + ply : s <= -TT_ADJUST_MIN ? s - ply
                                                              : s;
}
inline int scoreFromTT(int s, int ply)
{
    return s >= TT_ADJUST_MIN ? s - ply : s <= -TT_ADJUST_MIN ? s + ply
                                                              : s;
}

struct TTEntry
{
    uint64_t key = 0;
    int16_t score = 0;
    uint16_t move = 0;
    int8_t depth = -1;
    uint8_t genBound = 0; // age << 2 | bound; bound 0 = slots empty
};
static_assert(sizeof(TTEntry) == 16);
class TranspositionTable
{
    std::vector<TTEntry> table_;
    uint64_t mask_;
    uint8_t age_;

public:
    explicit TranspositionTable(size_t mb = 64)
    {
        resize(mb);
    }
    void resize(size_t mb)
    {
        size_t n = 1;
        while (n * 2 * sizeof(TTEntry) <= mb * 1024 * 1024)
            n *= 2;
        table_.assign(n, TTEntry{});
        mask_ = n - 1;
        age_ = 0;
    }
    void clear()
    {
        std::fill(table_.begin(), table_.end(), TTEntry{});
        age_ = 0;
    }
    void newSearch()
    {
        age_ = (age_ + 1) & 63;
    } // once per search call(not per iteration)
    const TTEntry *probe(uint64_t key) const
    {
        const TTEntry &e = table_[key & mask_];
        return (e.key == key && (e.genBound & 3) != 0) ? &e : nullptr;
    }

    void store(uint64_t key, int score, int depth, TTBound bound, Move best, int ply)
    {
        TTEntry &e = table_[key & mask_];
        const bool empty = (e.genBound & 3) == 0;
        const bool current = (e.genBound >> 2) == age_;
        if (!empty && current && bound != BOUND_EXACT && depth + 4 <= e.depth) // keep a deeper entry
            return;
        uint16_t move = best.move();
        if (move == 0 && e.key == key)
            move = e.move;
        e.key = key;
        e.score = (int16_t)std::clamp(scoreToTT(score, ply), -32000, 32000);
        e.move = move;
        e.depth = (int8_t)std::min(depth, 127);
        e.genBound = (uint8_t)((age_ << 2) | bound);
    }
};
struct SearchData
{
    Move killers[MAXPLY][2] = {};
    int history[2][64][64] = {};
    Move prevBest = Move::NO_MOVE; // last best
    Move rootBest = Move::NO_MOVE; // best
    uint64_t nodes = 0;
    std::atomic<bool> stop{false};
    TranspositionTable tt;
    std::chrono::steady_clock::time_point start;
    int timeLimitMs = -1; // no time limit by default
    int softLimitMs = -1;
    void checkTime()
    {
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
        if (timeLimitMs != -1 && ms >= timeLimitMs)
        {
            stop.store(true, std::memory_order_relaxed);
        }
    }
};
constexpr int VALUE[] = {
    100,
    320,
    330,
    500,
    900,
    20000,
    0};
void scoreMoves(const Board &board, Movelist &moves, Move ttMove, SearchData &sd, int ply)
{
    for (auto &m : moves)
    {
        int score = 0;
        if (m == ttMove)
        {
            score = 30000;
        }
        else if (m.typeOf() == Move::PROMOTION)
        {
            score = 9000;
        }
        else if (board.isCapture(m))
        { // mvv lva
            int victim = m.typeOf() == Move::ENPASSANT ? 0 : (int)board.at(m.to()).type();
            int attacker = board.at(m.from()).type();
            score = 10000 + VALUE[victim] * 10 - VALUE[attacker] / 10;
        }
        else if (m == sd.killers[ply][0])
        {
            score = 8000;
        }
        else if (m == sd.killers[ply][1])
        {
            score = 7000;
        }
        else
        {
            score = sd.history[(int)board.sideToMove()][m.from().index()][m.to().index()];
        }
        m.setScore(score);
    }
}
Move pickMove(Movelist &moves, int start)
{
    int best = start;
    for (int i = start + 1; i < moves.size(); i++)
    {
        if (moves[i].score() > moves[best].score())
            best = i;
    }
    std::swap(moves[start], moves[best]);
    return moves[start];
}
int qsearch(Board &board, int alpha, int beta, int ply, SearchData &sd)
{
    if ((++sd.nodes & 2047) == 0)
        sd.checkTime();
    if (sd.stop.load(std::memory_order_relaxed))
        return 0;
    if (ply >= MAXPLY)
        return relativeEvaluate(board);
    bool inCheck = board.inCheck();
    Movelist moves;
    int bestScore;

    if (inCheck)
    {
        movegen::legalmoves(moves, board);
        if (moves.empty())
            return -MATE + ply;
        bestScore = -INF;
    }
    else
    {
        int standPat = relativeEvaluate(board);
        if (standPat >= beta)
            return standPat;
        if (standPat > alpha)
            alpha = standPat;
        bestScore = standPat;
        movegen::legalmoves<movegen::MoveGenType::CAPTURE>(moves, board);
    }

    for (auto &m : moves)
    {
        int score = 0;
        if (board.isCapture(m))
        {
            int victim = (m.typeOf() == Move::ENPASSANT) ? 0 : (int)board.at(m.to()).type();
            int attacker = (int)board.at(m.from()).type();
            score = 10000 + VALUE[victim] * 10 - VALUE[attacker] / 10;
        }
        m.setScore(score);
    }

    for (int i = 0; i < moves.size(); i++)
    {
        Move m = pickMove(moves, i);

        board.makeMove(m);
        int score = -qsearch(board, -beta, -alpha, ply + 1, sd);
        board.unmakeMove(m);

        if (score > bestScore)
        {
            bestScore = score;
            if (score > alpha)
            {
                alpha = score;
                if (score >= beta)
                    return score;
            }
        }
    }
    return bestScore;
}

int negaMax(Board &board, int depth, int alpha, int beta, int ply, SearchData &sd)
{
    if (sd.stop.load(std::memory_order_relaxed))
        return 0;
    if ((++sd.nodes & 2047) == 0)
        sd.checkTime(); // check time every once in a while(every 2048 nodes to be exact)
    if (sd.stop.load(std::memory_order_relaxed))
        return 0;
    if (ply >= MAXPLY - 1)
        return relativeEvaluate(board);

    bool inCheck = board.inCheck();
    if (ply > 0)
    {
        if (board.isRepetition(1) || board.isInsufficientMaterial())
            return 0;
        alpha = std::max(alpha, -MATE + ply);
        beta = std::min(beta, MATE - ply - 1);
        if (alpha >= beta)
            return alpha;
    }

    if (inCheck && depth < MAXPLY - 2)
        depth++;
    if (depth <= 0)
        return qsearch(board, alpha, beta, ply, sd);

    const uint64_t key = board.hash();
    Move ttMove = (ply == 0) ? sd.prevBest : Move::NO_MOVE;
    if (const TTEntry *e = sd.tt.probe(key))
    {
        // 50 move counter isnt in hash, so dont trust stuff near the limit
        if (ply > 0 && e->depth >= depth && board.halfMoveClock() < 90)
        {
            const int s = scoreFromTT(e->score, ply);
            switch (e->genBound & 3)
            {
            case BOUND_EXACT:
                return s;
            case BOUND_LOWER:
                if (s >= beta)
                    return s;
                break;
            case BOUND_UPPER:
                if (s <= alpha)
                    return s;
                break;
            }
        }
        if (ply > 0)
            ttMove = Move(e->move);
    }

    Movelist moves;
    movegen::legalmoves(moves, board);
    if (moves.empty())
        return inCheck ? -MATE + ply : 0;

    if (ply > 0 && board.isHalfMoveDraw())
        return 0;

    scoreMoves(board, moves, ttMove, sd, ply);
    const int color = (int)board.sideToMove();
    const int origAlpha = alpha;
    int bestScore = -INF;
    Move bestMove = Move::NO_MOVE;

    for (int i = 0; i < moves.size(); i++)
    {
        Move m = pickMove(moves, i);
        const bool quiet = !board.isCapture(m) && m.typeOf() != Move::PROMOTION;

        board.makeMove(m);
        int score = -negaMax(board, depth - 1, -beta, -alpha, ply + 1, sd);
        board.unmakeMove(m);

        if (sd.stop.load(std::memory_order_relaxed))
            return 0;

        if (score > bestScore)
        {
            bestScore = score;
            bestMove = m;
            if (score > alpha)
            {
                alpha = score;
                if (ply == 0)
                    sd.rootBest = m;
                if (score >= beta) // failhigh
                {
                    if (quiet)
                    {
                        if (sd.killers[ply][0] != m)
                        {
                            sd.killers[ply][1] = sd.killers[ply][0];
                            sd.killers[ply][0] = m;
                        }
                        int &h = sd.history[color][m.from().index()][m.to().index()];
                        h = std::min(h + depth * depth, 6000);
                    }
                    break;
                }
            }
        }
    }

    const TTBound bound = bestScore >= beta       ? BOUND_LOWER
                          : bestScore > origAlpha ? BOUND_EXACT
                                                  : BOUND_UPPER;
    sd.tt.store(key, bestScore, depth, bound, bestMove, ply);
    return bestScore;
}
constexpr int MATE_IN_MAX = MATE - MAXPLY;
std::mutex outputMutex;
void uciPrint(const std::string &message)
{
    std::lock_guard<std::mutex> lock(outputMutex);
    std::cout << message << std::endl;
}
Move search(Board &board, int maxdepth, SearchData &sd)
{
    sd.start = std::chrono::steady_clock::now();
    sd.tt.newSearch();
    sd.nodes = 0;
    sd.prevBest = Move::NO_MOVE;

    auto elapsedMs = [&]() -> long long
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - sd.start)
            .count();
    };

    Movelist root;
    movegen::legalmoves(root, board);
    if (root.empty())
        return Move::NO_MOVE;
    Move best = root[0];

    // return forced moves to save time
    if (root.size() == 1 && sd.softLimitMs >= 0)
        return best;

    for (int depth = 1; depth <= maxdepth; depth++)
    {
        sd.rootBest = Move::NO_MOVE;
        int score = negaMax(board, depth, -INF, INF, 0, sd);
        if (sd.stop.load(std::memory_order_relaxed))
            break; // discard result from an interrupted search
        if (sd.rootBest != Move::NO_MOVE)
            best = sd.rootBest;
        sd.prevBest = best;

        std::string scoreStr;
        if (std::abs(score) >= MATE_IN_MAX)
        {
            int plies = MATE - std::abs(score);
            int movesToMate = (plies + 1) / 2;
            scoreStr = "mate " + std::to_string(score > 0 ? movesToMate : -movesToMate);
        }
        else
            scoreStr = "cp " + std::to_string(score);

        uciPrint("info depth " + std::to_string(depth) + " score " + scoreStr +
                 " nodes " + std::to_string(sd.nodes) + " time " + std::to_string(elapsedMs()) +
                 " pv " + uci::moveToUci(best));
        if (std::abs(score) >= MATE_IN_MAX)
            break; // forced mate found
        if (sd.softLimitMs >= 0 && elapsedMs() * 2 >= sd.softLimitMs)
            break; // the next iteration would probably not finish
    }
    return best;
}
Move chooseMove(Board &board, int maxdepth, SearchData &sd, OpeningBook &book)
{
    Move m = book.probe(board);
    if (m != Move::NO_MOVE)
        return m;
    return search(board, maxdepth, sd);
}
int main()
{
    Board board;
    SearchData sd;
    OpeningBook book;
    book.load("book.bin");

    std::thread searchThread;
    auto stopSearch = [&]()
    {
        if (searchThread.joinable())
        {
            sd.stop.store(true, std::memory_order_relaxed);
            searchThread.join();
        }
    };
    std::string command;

    while (std::getline(std::cin, command))
    {
        if (command == "uci")
        {
            uciPrint("id name Lulubot");
            uciPrint("id author Spectra");
            uciPrint("uciok");
        }
        else if (command == "isready")
        {
            uciPrint("readyok");
        }
        else if (command == "quit")
        {
            stopSearch();
            break;
        }
        else if (command == "ucinewgame")
        {
            stopSearch();
            board = Board();
            std::destroy_at(&sd);
            std::construct_at(&sd);
        }
        else if (command.starts_with("position"))
        {
            stopSearch();

            std::istringstream iss(command);
            std::string token;
            iss >> token; // get rid of the "position" in the beginning to get next arguments
            iss >> token;
            if (token == "startpos")
            {
                board.setFen(constants::STARTPOS);
                iss >> token;
            }
            if (token == "fen")
            {
                std::string fen;
                // read 6 tokens for fen notation
                for (int i = 0; i < 6; i++)
                {
                    std::string part;
                    iss >> part;
                    if (i > 0)
                        fen += " ";
                    fen += part;
                }

                board.setFen(fen);
                iss >> token;
            }
            if (token == "moves")
            {
                while (iss >> token)
                {
                    Move m = uci::uciToMove(board, token);
                    if (m == Move::NO_MOVE || !board.isLegal(m))
                        break;
                    board.makeMove<true>(m);
                }
            }
        }
        else if (command.starts_with("go"))
        {
            stopSearch();
            std::istringstream iss(command);
            std::string token;
            iss >> token; // get rid of the "go" in the beginning
            int wtime = -1, btime = -1, winc = 0, binc = 0;
            int movestogo = -1, movetime = -1;
            int depth = MAXPLY - 1;
            bool infinite = false, timed = false;

            while (iss >> token)
            {
                if (token == "wtime")
                {
                    iss >> wtime;
                    timed = true;
                }
                else if (token == "btime")
                {
                    iss >> btime;
                    timed = true;
                }
                else if (token == "winc")
                    iss >> winc;
                else if (token == "binc")
                    iss >> binc;
                else if (token == "movestogo")
                    iss >> movestogo;
                else if (token == "movetime")
                    iss >> movetime;
                else if (token == "depth")
                    iss >> depth;
                else if (token == "infinite")
                    infinite = true;
            }
            depth = std::clamp(depth, 1, MAXPLY - 1);

            int hardMs = -1; // abort the search at this point, no matter what (-1 = no limit)
            int softMs = -1; // don't start a new iteration once about half of this is used

            constexpr int OVERHEAD_MS = 50; // for lags etc. raise if losing on time

            if (movetime >= 0)
            {
                hardMs = std::max(1, movetime - 10);
            }
            else if (timed && !infinite)
            {
                const bool white = board.sideToMove() == chess::Color::WHITE;
                const int remaining = std::max(1, white ? wtime : btime);
                const int increment = std::max(0, white ? winc : binc);

                const int mtg = movestogo > 0 ? std::min(movestogo, 40) : 30;
                const int avail = std::max(1, remaining - OVERHEAD_MS);

                // Never plan to spend more than 1/4 of what's left on one move,or 1/2 when a time control is about to refill the clock.
                const int hardCap = std::max(1, avail / std::clamp(mtg / 2, 2, 4));

                softMs = std::min(avail / mtg + increment * 3 / 4, hardCap);
                softMs = std::max(softMs, 1);
                hardMs = std::max(softMs, std::min(softMs * 4, hardCap));
            }

            sd.stop.store(false, std::memory_order_relaxed);
            sd.timeLimitMs = hardMs;
            sd.softLimitMs = softMs;

            searchThread = std::thread(
                [&, searchBoard = board, depth]() mutable
                {
                    Move best = chooseMove(searchBoard, depth, sd, book);
                    if (best == Move::NO_MOVE)
                        uciPrint("bestmove 0000");
                    else
                        uciPrint("bestmove " + uci::moveToUci(best));
                });
        }
        else if (command == "stop")
        {
            stopSearch();
        }
    }
    stopSearch();
}