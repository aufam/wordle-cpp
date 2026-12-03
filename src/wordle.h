#pragma once

#include <string>
#include <optional>
#include <vector>
#include <unordered_map>
#include <memory>

struct WordList;

struct Wordle {
    static Wordle
    New(std::string answer, std::shared_ptr<const WordList> lst = {}, bool hard_mode = false, size_t max_guess = 6) {
        return {.answer = std::move(answer), .lst = lst, .max_guess = max_guess, .hard_mode = hard_mode};
    }

    struct Guess {
        std::string      word;
        std::vector<int> marks;
    };

    const std::string               answer;
    std::shared_ptr<const WordList> lst;
    const size_t                    max_guess;

    std::vector<Guess>            guesses     = {};
    std::string                   current     = {};
    std::unordered_map<char, int> keys        = {};
    bool                          hard_mode   = false;
    std::string                   prev_status = {};

    const std::vector<std::vector<std::string>> key_rows = {
        {"q", "w", "e", "r", "t", "y", "u", "i", "o", "p"},
        {"a", "s", "d", "f", "g", "h", "j", "k", "l"},
        {"enter", "z", "x", "c", "v", "b", "n", "m", "back"},
    };

    // render initial page
    std::string Page();

    // render new game
    std::string Game();

    // render toast
    std::string Toast(std::string msg, std::optional<std::string> swap = std::nullopt);

    // render toggle hard mode
    std::string ToggleHardMode(bool do_toggle = false);

    // render a single row
    std::string Row(size_t row, bool flash = false, bool shake = false, std::optional<std::string> swap = std::nullopt);

    // render a single tile
    std::string Tile(size_t row, size_t col, bool flash = false, std::optional<std::string> swap = std::nullopt);

    // render a single key
    std::string Key(std::string k, bool disable = false, std::optional<std::string> swap = std::nullopt);

    // render game over
    std::string GameOver(std::string status, std::optional<std::string> swap = std::nullopt);

    // render htmx oob
    std::string Press(std::string key);

    std::pair<std::vector<int>, std::string> score(std::string word);
};
