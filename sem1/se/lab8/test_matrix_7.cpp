#include <gtest/gtest.h>
#include <cstdlib>

#define main matrix_program_main
#include "matrix.cpp"
#undef main

// UT01: Valid matrix
TEST(UnitTesting, UT01_ValidMatrix)
{
    EXPECT_TRUE(validateMatrix({{1, 2}, {3, 4}}));
}

// UT02: Empty matrix
TEST(UnitTesting, UT02_EmptyMatrix)
{
    EXPECT_FALSE(validateMatrix({}));
}

// UT03: Matrix with no columns
TEST(UnitTesting, UT03_EmptyColumns)
{
    EXPECT_FALSE(validateMatrix({{}}));
}

// UT04: Irregular matrix
TEST(UnitTesting, UT04_IrregularMatrix)
{
    EXPECT_FALSE(validateMatrix({{1, 2}, {3}}));
}

// Matrix addition
TEST(UnitTesting, MatrixAddition)
{
    vector<vector<int>> a = {{1, 2}, {3, 4}};
    vector<vector<int>> b = {{5, 6}, {7, 8}};
    vector<vector<int>> expected = {{6, 8}, {10, 12}};

    EXPECT_EQ(addMatrices(a, b), expected);
}

// Matrix multiplication
TEST(UnitTesting, MatrixMultiplication)
{
    vector<vector<int>> a = {{1, 2}, {3, 4}};
    vector<vector<int>> b = {{5, 6}, {7, 8}};
    vector<vector<int>> expected = {{19, 22}, {43, 50}};

    EXPECT_EQ(multiplyMatrices(a, b), expected);
}

// Square matrix transpose
TEST(UnitTesting, SquareTranspose)
{
    vector<vector<int>> a = {{1, 2}, {3, 4}};
    vector<vector<int>> expected = {{1, 3}, {2, 4}};

    EXPECT_EQ(transposeMatrix(a), expected);
}

// Rectangular matrix transpose
TEST(UnitTesting, RectangularTranspose)
{
    vector<vector<int>> a = {
        {1, 2, 3},
        {4, 5, 6}
    };

    vector<vector<int>> expected = {
        {1, 4},
        {2, 5},
        {3, 6}
    };

    EXPECT_EXIT(
        {
            std::_Exit(
                transposeMatrix(a) == expected ? 0 : 1
            );
        },
        ::testing::ExitedWithCode(0),
        ""
    );
}