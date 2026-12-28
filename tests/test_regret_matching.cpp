#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <limits>
#include <vector>

#include "solver/strategy.hpp"

TEST_CASE("regret matching matches the closed form") {
    struct Row {
        std::vector<double> regrets;
        std::vector<double> expected;
    };
    Row rows[] = {
        {{3.0, 1.0, -2.0}, {0.75, 0.25, 0.0}},
        {{-1.0, 0.0, -5.0, 0.0}, {0.25, 0.25, 0.25, 0.25}},
        {{0.0, 0.0, 0.0}, {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}},
        {{-1.0, -2.0, -3.0}, {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}},
        {{2.0, -1.0, 4.0, 0.0}, {1.0 / 3.0, 0.0, 2.0 / 3.0, 0.0}},
        {{4.0}, {1.0}},
    };
    for (const Row& row : rows) {
        std::vector<double> strategy = row.regrets;
        regret_matching_in_place(strategy);
        REQUIRE(strategy.size() == row.expected.size());
        for (std::size_t i = 0; i < strategy.size(); ++i)
            CHECK(strategy[i] == Catch::Approx(row.expected[i]));
    }
}

TEST_CASE("regret matching stays a distribution when the sum overflows") {
    std::vector<double> huge = {1e308, 1e308, 5e307};
    regret_matching_in_place(huge);
    CHECK(huge[0] == Catch::Approx(0.4));
    CHECK(huge[1] == Catch::Approx(0.4));
    CHECK(huge[2] == Catch::Approx(0.2));

    std::vector<double> infinite = {std::numeric_limits<double>::infinity(),
                                    1.0};
    regret_matching_in_place(infinite);
    CHECK(infinite[0] == Catch::Approx(0.5));
    CHECK(infinite[1] == Catch::Approx(0.5));
}
