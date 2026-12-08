#include <gtest/gtest.h>
#include <cstdlib>
#include <sstream>
#include <string>

#define main matrix_program_main
#include "matrix.cpp"
#undef main

using Matrix = std::vector<std::vector<int>>;
namespace {
const Matrix A{{1,2},{3,4}}, B{{5,6},{7,8}};
const Matrix R{{1,2,3},{4,5,6}}, S{{7,8},{9,10},{11,12}};
const Matrix Empty{}, Sum{{6,8},{10,12}}, Product{{58,64},{139,154}};
const Matrix AT{{1,3},{2,4}}, RT{{1,4},{2,5},{3,6}};
const std::string invalidMatrix = "Invalid matrix or incompatible dimensions.\n";
const std::string menu = "===== MATRIX OPERATIONS =====\n"
    "1. Matrix Addition\n2. Matrix Multiplication\n3. Matrix Transpose\n4. Exit\nEnter your choice: ";

// Temporarily redirect cin and cout, then restore them after each test.
class Console {
    std::istringstream input;
    std::ostringstream output;
    std::streambuf *oldIn, *oldOut;
    std::ios::iostate inState, outState;
public:
    explicit Console(const std::string& text = "") : input(text) {
        inState = std::cin.rdstate();
        outState = std::cout.rdstate();
        oldIn = std::cin.rdbuf(input.rdbuf());
        oldOut = std::cout.rdbuf(output.rdbuf());
    }
    ~Console() {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
        std::cin.clear(inState);
        std::cout.clear(outState);
    }
    std::string str() const { return output.str(); }
};
Matrix readMatrix(int rows, int cols, const std::string& text) {
    Console console(text);
    return inputMatrix(rows, cols);
}
std::string printed(const Matrix& matrix) {
    Console console;
    printMatrix(matrix);
    return console.str();
}
std::string expectedMatrix(const Matrix& matrix) {
    std::string result = "Result:\n";
    for (const auto& row : matrix) {
        for (int value : row) result += std::to_string(value) + "\t";
        result += "\n";
    }
    return result;
}
struct ProgramResult { int exitCode; std::string output; };
ProgramResult runProgram(const std::string& text) {
    Console console(text);
    int code = matrix_program_main();
    return {code, console.str()};
}
bool endsWith(const std::string& text, const std::string& suffix) {
    return text.size() >= suffix.size() &&
        text.compare(text.size()-suffix.size(), suffix.size(), suffix) == 0;
}
void expectProgram(const std::string& input, const std::string& expected) {
    auto result = runProgram(input);
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_TRUE(endsWith(result.output, expected)) << result.output;
    if (expected == menu) EXPECT_EQ(result.output, menu);
}
// Expect normal success in a child process. Crashes remain failed tests.
// No initializer-list commas occur directly inside EXPECT_EXIT macros.
void expectTransposeSafely(const Matrix& matrix, const Matrix& expected) {
    EXPECT_EXIT(std::_Exit(transposeMatrix(matrix) == expected ? 0 : 1),
        ::testing::ExitedWithCode(0), "");
}
void expectProgramSafely(const std::string& input, const Matrix& expected) {
    const std::string suffix = expectedMatrix(expected);
    EXPECT_EXIT({
        auto result = runProgram(input);
        bool ok = result.exitCode == 0 && endsWith(result.output, suffix);
        if (!ok) std::cerr << result.output;
        std::_Exit(ok ? 0 : 1);
    }, ::testing::ExitedWithCode(0), "");
}
} // namespace

// 1. UNIT TESTING (25 cases)
TEST(UnitTesting, UT01_ValidMatrix) { EXPECT_TRUE(validateMatrix(A)); }
TEST(UnitTesting, UT02_EmptyMatrix) { EXPECT_FALSE(validateMatrix(Empty)); }
TEST(UnitTesting, UT03_EmptyColumns) { EXPECT_FALSE(validateMatrix({{}})); }
TEST(UnitTesting, UT04_IrregularMatrix) { EXPECT_FALSE(validateMatrix({{1,2},{3}})); }
TEST(UnitTesting, UT05_ZeroAndNegative) { EXPECT_TRUE(validateMatrix({{0,-2}})); }
TEST(UnitTesting, UT06_ValidDimensions) { EXPECT_EQ(getDimensions(R), std::make_pair(2,3)); }
TEST(UnitTesting, UT07_InvalidDimensions) { EXPECT_EQ(getDimensions({{1},{2,3}}), std::make_pair(-1,-1)); }
TEST(UnitTesting, UT08_Addition) { EXPECT_EQ(addMatrices(A,B), Sum); }
TEST(UnitTesting, UT09_AddIncompatible) { EXPECT_EQ(addMatrices(A,R), Empty); }
TEST(UnitTesting, UT10_AddInvalidA) { EXPECT_EQ(addMatrices(Empty,A), Empty); }
TEST(UnitTesting, UT11_AddInvalidB) { EXPECT_EQ(addMatrices(A,Empty), Empty); }
TEST(UnitTesting, UT12_Multiplication) { EXPECT_EQ(multiplyMatrices(R,S), Product); }
TEST(UnitTesting, UT13_MultiplyIncompatible) { EXPECT_EQ(multiplyMatrices(A,S), Empty); }
TEST(UnitTesting, UT14_MultiplyInvalidA) { EXPECT_EQ(multiplyMatrices(Empty,A), Empty); }
TEST(UnitTesting, UT15_MultiplyInvalidB) { EXPECT_EQ(multiplyMatrices(A,Empty), Empty); }
TEST(UnitTesting, UT16_SquareTranspose) { EXPECT_EQ(transposeMatrix(A), AT); }
TEST(UnitTesting, UT17_EmptyTranspose) { EXPECT_EQ(transposeMatrix(Empty), Empty); }
TEST(UnitTesting, UT18_RectangularTranspose) { expectTransposeSafely(R, RT); }
TEST(UnitTesting, UT19_RowTranspose) { expectTransposeSafely({{1,2,3}}, {{1},{2},{3}}); }
TEST(UnitTesting, UT20_InputMatrix) { EXPECT_EQ(readMatrix(2,2,"1 2 3 4"), A); }
TEST(UnitTesting, UT21_ZeroRows) { EXPECT_EQ(readMatrix(0,2,""), Empty); }
TEST(UnitTesting, UT22_ZeroColumns) { EXPECT_EQ(readMatrix(2,0,""), Empty); }
TEST(UnitTesting, UT23_InvalidElement) { EXPECT_EQ(readMatrix(1,2,"1 x"), Empty); }
TEST(UnitTesting, UT24_PrintMatrix) { EXPECT_EQ(printed(A), expectedMatrix(A)); }
TEST(UnitTesting, UT25_PrintInvalidMatrix) { EXPECT_EQ(printed(Empty), invalidMatrix); }

// 2. INTEGRATION TESTING (6 cases)
TEST(IntegrationTesting, IT01_InputThenAdd) {
    Console console("1 2 3 4 5 6 7 8");
    Matrix a = inputMatrix(2,2);
    Matrix b = inputMatrix(2,2);
    EXPECT_EQ(addMatrices(a,b), Sum);
}
TEST(IntegrationTesting, IT02_InputThenMultiply) {
    Console console("1 2 3 4 5 6 7 8 9 10 11 12");
    Matrix a = inputMatrix(2,3);
    Matrix b = inputMatrix(3,2);
    EXPECT_EQ(multiplyMatrices(a,b), Product);
}
TEST(IntegrationTesting, IT03_AddThenPrintError) {
    EXPECT_EQ(printed(addMatrices(A,R)), invalidMatrix);
}
TEST(IntegrationTesting, IT04_AddThenTransposeSquare) {
    const Matrix expected{{6,10},{8,12}};
    EXPECT_EQ(transposeMatrix(addMatrices(A,B)), expected);
}
TEST(IntegrationTesting, IT05_AddThenTransposeRectangular) {
    const Matrix expected{{2,8},{4,10},{6,12}};
    EXPECT_EXIT(std::_Exit(transposeMatrix(addMatrices(R,R)) == expected ? 0 : 1),
        ::testing::ExitedWithCode(0), "");
}
TEST(IntegrationTesting, IT06_FailedInputThenAdd) {
    Matrix invalid = readMatrix(1,2,"1 x");
    EXPECT_EQ(addMatrices(invalid,A), Empty);
}

// 3. SYSTEM TESTING (9 cases)
// Input strings contain the menu choice, dimensions and matrix elements.
TEST(SystemTesting, ST01_Addition) { expectProgram("1 2 2 1 2 3 4 2 2 5 6 7 8", expectedMatrix(Sum)); }
TEST(SystemTesting, ST02_Multiplication) { expectProgram("2 2 3 1 2 3 4 5 6 3 2 7 8 9 10 11 12", expectedMatrix(Product)); }
TEST(SystemTesting, ST03_SquareTranspose) { expectProgram("3 2 2 1 2 3 4", expectedMatrix(AT)); }
TEST(SystemTesting, ST04_RectangularTranspose) { expectProgramSafely("3 2 3 1 2 3 4 5 6", RT); }
TEST(SystemTesting, ST05_Exit) { expectProgram("4", menu); }
TEST(SystemTesting, ST06_NonNumericChoice) { expectProgram("abc", "Invalid input.\n"); }
TEST(SystemTesting, ST07_IncompatibleAddition) { expectProgram("1 1 2 1 2 2 1 3 4", invalidMatrix); }
TEST(SystemTesting, ST08_InvalidDimensionsB) { expectProgram("1 1 1 2 x 1", "Invalid dimensions.\n"); }
TEST(SystemTesting, ST09_InvalidElementB) { expectProgram("2 1 1 2 1 1 x", "Invalid Matrix B.\n"); }

// 4A. EQUIVALENCE PARTITIONING (8 cases)
TEST(EquivalencePartitioning, EP01_ValidNegativeAndZero) { expectProgram("1 1 2 -1 0 1 2 1 2", expectedMatrix({{0,2}})); }
TEST(EquivalencePartitioning, EP02_IncompatibleMultiplication) { expectProgram("2 1 2 2 3 1 2 4 5", invalidMatrix); }
TEST(EquivalencePartitioning, EP03_ColumnTranspose) { expectProgramSafely("3 3 1 1 2 3", {{1,2,3}}); }
TEST(EquivalencePartitioning, EP04_NegativeDimensionsA) { expectProgram("3 -2 2", "Invalid Matrix A.\n"); }
TEST(EquivalencePartitioning, EP05_NonNumericDimensionsA) { expectProgram("3 x 2", "Invalid dimensions.\n"); }
TEST(EquivalencePartitioning, EP06_InvalidElementA) { expectProgram("3 1 2 1 x", "Invalid Matrix A.\n"); }
TEST(EquivalencePartitioning, EP07_InvalidChoice) { expectProgram("9", "Invalid choice.\n"); }
TEST(EquivalencePartitioning, EP08_ZeroRowsB) { expectProgram("1 1 1 2 0 1", "Invalid Matrix B.\n"); }

// 4B. BOUNDARY VALUE ANALYSIS (15 cases)
TEST(BoundaryValueAnalysis, BVA01_ChoiceBelowMinimum) { expectProgram("0", "Invalid choice.\n"); }
TEST(BoundaryValueAnalysis, BVA02_ChoiceOne) { expectProgram("1 1 1 2 1 1 3", expectedMatrix({{5}})); }
TEST(BoundaryValueAnalysis, BVA03_ChoiceTwo) { expectProgram("2 1 1 2 1 1 3", expectedMatrix({{6}})); }
TEST(BoundaryValueAnalysis, BVA04_ChoiceThree) { expectProgram("3 1 1 7", expectedMatrix({{7}})); }
TEST(BoundaryValueAnalysis, BVA05_ChoiceFour) { expectProgram("4", menu); }
TEST(BoundaryValueAnalysis, BVA06_ChoiceAboveMaximum) { expectProgram("5", "Invalid choice.\n"); }
TEST(BoundaryValueAnalysis, BVA07_NegativeRows) { expectProgram("3 -1 1", "Invalid Matrix A.\n"); }
TEST(BoundaryValueAnalysis, BVA08_ZeroRows) { expectProgram("3 0 1", "Invalid Matrix A.\n"); }
TEST(BoundaryValueAnalysis, BVA09_MinimumMatrix) { expectProgram("3 1 1 7", expectedMatrix({{7}})); }
TEST(BoundaryValueAnalysis, BVA10_TwoByOneTranspose) { expectProgramSafely("3 2 1 7 8", {{7,8}}); }
TEST(BoundaryValueAnalysis, BVA11_ZeroColumns) { expectProgram("3 1 0", "Invalid Matrix A.\n"); }
TEST(BoundaryValueAnalysis, BVA12_OneByTwoTranspose) { expectProgramSafely("3 1 2 7 8", {{7},{8}}); }
TEST(BoundaryValueAnalysis, BVA13_TooManyRowsB) { expectProgram("2 1 2 2 3 3 1 4 5 6", invalidMatrix); }
TEST(BoundaryValueAnalysis, BVA14_CompatibleDimensions) { expectProgram("2 1 2 2 3 2 1 4 5", expectedMatrix({{23}})); }
TEST(BoundaryValueAnalysis, BVA15_TooFewRowsB) { expectProgram("2 1 2 2 3 1 1 4", invalidMatrix); }
