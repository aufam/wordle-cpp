#include <mup/html.h>
#include <fmt/ranges.h>
#include "wordle.h"

using namespace mup::html;

auto tile_label(char letter, int m) {
    const char *desc;
    switch (m) {
    case 3: desc = "correct spot"; break;
    case 2: desc = "in the word, wrong spot"; break;
    case 1: desc = "not in the word"; break;
    default: desc = ""; break;
    }

    return fmt::format("{:c}, {}", letter - 'a' + 'A', desc);
};

std::string Wordle::Tile(size_t i, size_t j, bool flash, std::optional<std::string> swap) {
    auto &g = *this;

    std::vector<std::string> classes = {"tile"};
    if (flash)
        classes.push_back("flip");

    std::optional<std::string> style, label;
    std::string                content;

    if (i < g.guesses.size()) {
        auto &guessed = g.guesses[i];
        content       = guessed.word[j];

        auto m = guessed.marks[j];
        if (m == 3)
            classes.push_back("correct");
        else if (m == 2)
            classes.push_back("present");
        else if (m == 1)
            classes.push_back("absent");

        style = fmt::format("animation-delay: {}ms", j * 280);
        label = tile_label(guessed.word[j], guessed.marks[j]);
    } else if (i == g.guesses.size()) {
        classes.push_back("typed");
        if (j < g.current.size())
            content = g.current[j];
    }

    return div_<>{
        id          = fmt::format("tile-{}-{}", i, j),
        class_      = fmt::format("{}", fmt::join(classes, " ")),
        role        = "gridcell",
        hx_swap_oob = swap,
        style_      = style,
        aria_label  = label,

        content
    };
}
