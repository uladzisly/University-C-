#include "CppUnitTest.h"
#include "../Variant20/Calculation.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab9 {
TEST_CLASS(Variant20Tests) {
public:
    TEST_METHOD(EqualValues) {
        auto a = calculate(1, 0);
        Assert::AreEqual(1., a.r, 1e-10);
        Assert::AreEqual(1., a.s, 1e-10);
        Assert::AreEqual(1., a.c, 1e-10);
    }
    TEST_METHOD(RWins) {
        auto a = calculate(1, 1);
        Assert::AreEqual(1.850815717681, a.r, 1e-10);
        Assert::AreEqual(1., a.s, 1e-10);
        Assert::AreEqual(a.r, a.c);
    }
    TEST_METHOD(SWins) {
        auto a = calculate(2, 0);
        Assert::AreEqual(1.093307245859, a.s, 1e-10);
        Assert::AreEqual(a.s, a.c);
    }
    TEST_METHOD(NegativeY) {
        auto a = calculate(1, -2);
        Assert::AreEqual(-1.529885656466, a.r, 1e-10);
        Assert::AreEqual(1., a.c, 1e-10);
    }
    TEST_METHOD(SmallX) {
        auto a = calculate(1e-310, 0);
        Assert::AreEqual(8.937014464634, a.c, 1e-10);
    }
    TEST_METHOD(NearPole) {
        double y = std::sqrt(1.57079632679);
        Assert::IsTrue(calculate(1, y).r > 1e11);
    }
    TEST_METHOD(ZeroX) {
        Assert::ExpectException<std::domain_error>(
            [] { calculate(0, 1); });
    }
    TEST_METHOD(NegativeX) {
        Assert::ExpectException<std::domain_error>(
            [] { calculate(-1, 0); });
    }
    TEST_METHOD(Pole) {
        Assert::ExpectException<std::domain_error>(
            [] { calculate(1, std::sqrt(acos(0.))); });
    }
    TEST_METHOD(NotFinite) {
        Assert::ExpectException<std::invalid_argument>(
            [] { calculate(NAN, 1); });
        Assert::ExpectException<std::invalid_argument>(
            [] { calculate(1, INFINITY); });
    }
    TEST_METHOD(AngleOverflow) {
        Assert::ExpectException<std::overflow_error>(
            [] { calculate(1, 1e200); });
    }
    TEST_METHOD(LargeValues) {
        auto a = calculate(1e200, 1e200);
        Assert::IsTrue(std::isfinite(a.c));
    }
};
}
