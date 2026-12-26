// one time use to build opening book binary
// i used november 2025 games from https://database.nikonoel.fr to build the .bin file
// ./build_book [.pgn file to build the book from] book.bin [maxply] [mingames]
#include "book.hpp"
#include <iostream>
#include <unordered_map>
#include <vector>

class BookBuilder : public pgn::Visitor
{
public:
    struct Stat
    {
        uint32_t played = 0, points = 0;
    };
    std::unordered_map<uint64_t, std::unordered_map<uint16_t, Stat>> stats;
    uint64_t games = 0;

    explicit BookBuilder(int maxPly) : maxPly_(maxPly) {}

    void startPgn() override
    {
        board_ = Board();
        steps_.clear();
        result_ = -1;
        bad_ = false;
    }

    void header(std::string_view key, std::string_view value) override
    {
        if (key == "FEN")
            skipPgn(true); // custom start pos not suitable for book
        else if (key == "Result")
            result_ = value == "1-0" ? 2 : value == "0-1"   ? 0
                                       : value == "1/2-1/2" ? 1
                                                            : -1;
    }

    void startMoves() override {}

    void move(std::string_view san, std::string_view) override
    {
        while (!san.empty() && (san.back() == '!' || san.back() == '?'))
            san.remove_suffix(1);
        if (san.empty() || bad_ || (int)steps_.size() >= maxPly_)
            return;

        Move m = Move::NO_MOVE;
        try
        {
            m = uci::parseSan(board_, san);
        }
        catch (...)
        {
            bad_ = true;
            return;
        }
        if (m == Move::NO_MOVE)
        {
            bad_ = true;
            return;
        }

        steps_.push_back({board_.hash(), packMove(m), board_.sideToMove() == Color::WHITE});
        board_.makeMove<true>(m);
    }

    void endPgn() override
    {
        if (bad_ || result_ < 0 || steps_.empty())
            return;
        for (const Step &s : steps_)
        {
            Stat &st = stats[s.key][s.move];
            st.played++;
            st.points += s.white ? result_ : 2 - result_; // from whites side 2 / 1 / 0
        }
        games++;
    }

private:
    struct Step
    {
        uint64_t key;
        uint16_t move;
        bool white;
    };
    int maxPly_;
    Board board_;
    std::vector<Step> steps_;
    int result_ = -1;
    bool bad_ = false;
};

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        std::cerr << "usage: build_book games.pgn book.bin [maxPly] [minGames]\n";
        return 1;
    }
    int maxPly = argc > 3 ? std::atoi(argv[3]) : 16;
    uint32_t minGames = argc > 4 ? (uint32_t)std::atoi(argv[4]) : 5;

    std::ifstream in(argv[1]);
    if (!in)
    {
        std::cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }

    BookBuilder builder(maxPly);
    pgn::StreamParser parser(in);
    auto err = parser.readGames(builder);
    if (err)
    {
        std::cerr << "PGN error code " << static_cast<int>(err.code()) << "\n";
        return 1;
    }

    std::vector<BookEntry> entries;
    for (const auto &[key, moves] : builder.stats)
        for (const auto &[move, st] : moves)
            if (st.played >= minGames && st.points > 0)
                entries.push_back({key, st.points, move});

    if (!OpeningBook::save(argv[2], entries))
    {
        std::cerr << "cannot write " << argv[2] << "\n";
        return 1;
    }
    std::cout << builder.games << " games, " << entries.size() << " book moves\n";
}