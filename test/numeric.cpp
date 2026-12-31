#include <wtl/numeric.hpp>
#include <wtl/exception.hpp>
#include <wtl/iostr.hpp>

inline void test_approx() {
    WTL_ASSERT(wtl::approx(0.0, 0.0));
    WTL_ASSERT(wtl::approx(1.0, 1.0));
    WTL_ASSERT(wtl::approx(1.0, 1.0 + std::numeric_limits<double>::epsilon()));
    WTL_ASSERT(!wtl::approx(1.0, 1.000001));
    WTL_ASSERT(!wtl::approx(1.0, 1.0 + 10 * std::numeric_limits<double>::epsilon()));
}

inline void test_vector_empty() {
    std::vector<double> v;
    WTL_ASSERT(wtl::sum(v) == 0.0);
    WTL_ASSERT(wtl::kahan_sum(v.begin(), v.end()) == 0.0);
    WTL_ASSERT(wtl::prod(v) == 1.0);
    WTL_ASSERT(std::isnan(wtl::mean(v)));
    WTL_ASSERT(std::isnan(wtl::geomean(v)));
    WTL_ASSERT(std::isnan(wtl::median(&v)));
    WTL_ASSERT(wtl::devsq(v) == 0.0);
    WTL_ASSERT(std::isnan(wtl::qmean(v)));
    WTL_ASSERT(std::isnan(wtl::rmsd(v)));
    WTL_ASSERT(std::isnan(wtl::var(v)));
    WTL_ASSERT(std::isnan(wtl::sd(v)));
    WTL_ASSERT(std::isnan(wtl::sem(v)));
    WTL_ASSERT(std::isnan(wtl::mean(v.begin(), v.end())));
    WTL_ASSERT(std::isnan(wtl::geomean(v.begin(), v.end())));
    WTL_ASSERT(std::isnan(wtl::median(v.begin(), v.end())));
    WTL_ASSERT(wtl::devsq(v.begin(), v.end()) == 0.0);
    WTL_ASSERT(std::isnan(wtl::qmean(v.begin(), v.end())));
    WTL_ASSERT(std::isnan(wtl::rmsd(v.begin(), v.end())));
    WTL_ASSERT(std::isnan(wtl::var(v.begin(), v.end())));
    WTL_ASSERT(std::isnan(wtl::sd(v.begin(), v.end())));
    WTL_ASSERT(std::isnan(wtl::sem(v.begin(), v.end())));
}

inline void test_vector_123() {
    std::vector<double> v{1.0, 2.0, 3.0};
    WTL_ASSERT(wtl::approx(wtl::sum(v), 6.0));
    WTL_ASSERT(wtl::approx(wtl::kahan_sum(v.begin(), v.end()), 6.0));
    WTL_ASSERT(wtl::approx(wtl::prod(v), 6.0));
    WTL_ASSERT(wtl::approx(wtl::mean(v), 2.0));
    WTL_ASSERT(wtl::approx(wtl::geomean(v), std::pow(6.0, 1.0 / 3.0)));
    WTL_ASSERT(wtl::approx(wtl::devsq(v, 2.0), 2.0));
    WTL_ASSERT(wtl::approx(wtl::qmean(v, 2.0), 2.0 / 3.0));
    WTL_ASSERT(wtl::approx(wtl::rmsd(v, 2.0), std::sqrt(2.0 / 3.0)));
    WTL_ASSERT(wtl::approx(wtl::var(v), 1.0));
    WTL_ASSERT(wtl::approx(wtl::sd(v), 1.0));
    WTL_ASSERT(wtl::approx(wtl::sem(v), 1.0 / std::sqrt(3.0)));
}

inline void test_integral() {
    constexpr double pi = 3.14159265358979323846;
    WTL_ASSERT(wtl::approx(1.0,
        wtl::integrate([](double x){return 1.0 + x * 0.0;}, 0.0, 1.0)));
    WTL_ASSERT(wtl::approx(0.5,
        wtl::integrate([](double x){return x;}, 0.0, 1.0)));
    WTL_ASSERT(wtl::approx(2.0,
        wtl::integrate([](double x){return std::sin(x);}, 0.0, pi), 1e-7));
    WTL_ASSERT(wtl::approx(0.0,
        wtl::integrate([](double x){return std::cos(x);}, 0.0, pi), 1e-14));
    WTL_ASSERT(wtl::approx(pi / 4.0,
        wtl::integrate([](double x){return std::sqrt(1 - x * x);}, 0.0, 1.0), 1e-3));
    WTL_ASSERT(wtl::approx(0.5 * std::sqrt(pi),
        wtl::integrate([](double x){return std::exp(- x * x);}, 0.0, 10.0)));
}

inline void test_valarray() {
    std::cout.precision(16);
    std::cout << wtl::lin_spaced(11) << std::endl;
    std::cout << wtl::round(wtl::lin_spaced(11), 100) << std::endl;
    std::cout << wtl::lin_spaced(51) << std::endl;
    std::cout << wtl::round(wtl::lin_spaced(51), 100) << std::endl;
}

int main() {
    test_approx();
    test_integral();
    test_valarray();
    test_vector_empty();
    test_vector_123();
    return 0;
}
