#pragma once
#include "chess.hpp"
#include <algorithm>
#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <random>
#include <fstream>

using namespace chess;

struct BookEntry
{
    uint64_t key; // hash of board before move
    uint32_t weight;
    uint16_t move;
};

inline uint16_t packMove(const Move &m)
{
    std::string s = uci::moveToUci(m); // e2e4 e7e8q etc, castling as e1g1
    int from = (s[1] - '1') * 8 + (s[0] - 'a');
    int to = (s[3] - '1') * 8 + (s[2] - 'a');
    int promo = 0;
    if (s.size() == 5)
        promo = (s[4] == 'n') ? 1 : (s[4] == 'b') ? 2
                                : (s[4] == 'r')   ? 3
                                                  : 4;
    return (uint16_t)(from | (to << 6) | (promo << 12));
}

inline std::string unpackMove(uint16_t v)
{
    int from = v & 63, to = (v >> 6) & 63, promo = v >> 12;
    std::string s;
    s += char('a' + (from & 7));
    s += char('1' + (from >> 3));
    s += char('a' + (to & 7));
    s += char('1' + (to >> 3));
    if (promo)
        s += "nbrq"[promo - 1];
    return s;
}

class OpeningBook
{
    std::vector<BookEntry> entries_;
    std::mt19937_64 rng_{std::random_device{}()};

public:
    static bool save(const std::string &path, std::vector<BookEntry> entries)
    {
        std::sort(entries.begin(), entries.end(), [](const BookEntry &a, const BookEntry &b)
                  { return a.key != b.key ? a.key < b.key : a.weight > b.weight; });
        std::ofstream out(path, std::ios::binary);
        if (!out)
            return false;
        uint64_t startKey = Board().hash();
        uint32_t n = (uint32_t)entries.size();
        out.write("CBK1", 4);
        out.write(reinterpret_cast<const char *>(&startKey), 8);
        out.write(reinterpret_cast<const char *>(&n), 4);
        for (const auto &e : entries)
        {
            out.write(reinterpret_cast<const char *>(&e.key), 8);
            out.write(reinterpret_cast<const char *>(&e.move), 2);
            out.write(reinterpret_cast<const char *>(&e.weight), 4);
        }
        return bool(out);
    }
    bool load(std::string const &path)
    {
        std::ifstream in(path, std::ios::binary);
        if (!in)
            return false;
        char idk[4];
        uint64_t startKey = 0;
        uint32_t n = 0;
        in.read(idk, 4);
        in.read(reinterpret_cast<char *>(&startKey), 8);
        in.read(reinterpret_cast<char *>(&n), 4);
        if (!in || std::memcmp(idk, "CBK1", 4) != 0)
            return false;
        if (startKey != Board().hash())
            return false; // something went wrong somehow
        entries_.resize(n);
        for (auto &e : entries_)
        {
            in.read(reinterpret_cast<char *>(&e.key), 8);
            in.read(reinterpret_cast<char *>(&e.move), 2);
            in.read(reinterpret_cast<char *>(&e.weight), 4);
        }
        return bool(in);
    }
    Move probe(const Board &board) //return best or nomove if not in book
    {
        const uint64_t key = board.hash();
        auto first = std::lower_bound(entries_.begin(), entries_.end(), key, [](const BookEntry &e, uint64_t k)
                                      { return e.key < k; });
        auto last = first;
        uint64_t total = 0;
        for (; last != entries_.end() && last->key == key; ++last)
            total += last->weight;
        if (first == last || total == 0)
            return Move::NO_MOVE;

        uint64_t r = std::uniform_int_distribution<uint64_t>(0, total - 1)(rng_);
        for (auto e = first; e != last; ++e)
        {
            if (r < e->weight)
            {
                Move m = uci::uciToMove(board, unpackMove(e->move));
                if (m != Move::NO_MOVE && board.isLegal(m))
                    return m;
                return Move::NO_MOVE;
            }
            r -= e->weight;
        }
        return Move::NO_MOVE;
    }
};