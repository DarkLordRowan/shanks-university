#ifndef PI_4_ITERATOR_HPP
#define PI_4_ITERATOR_HPP
#pragma once

#include <numbers>

#include "../series_base.hpp"

/**
 * @file pi_4_iterator.hpp
 * @brief Iterator for the Gregory-Leibniz-like series related to x * pi / 4.
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 */

namespace shanks {
namespace series {

/**
 * @brief Taylor series iterator for the function f(x) = x * pi / 4.
 *
 * This class implements an alternating series expansion whose sum is x * pi / 4.
 *
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 * @tparam T Floating-point type for series elements (AcceptedLike).
 * @tparam K Unsigned integral type for indexing (UnsignedIntLike).
 */
template <AcceptedLike T, UnsignedIntLike K>
class pi_4_iterator final : public series_base_succ<T, K> {
public:
    /**
     * @brief Default constructor for pi_4_iterator.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     */
    explicit pi_4_iterator(T x) : series_base_succ<T, K>(x) {
        if (this->is_invalid()) throw std::invalid_argument("Invalid series argument");
    }

    /**
     * @brief Retrieves the analytic sum of the series (x * pi / 4).
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return T The value of x * pi / 4.
     */
    T get_sum() const override { return this->x * utils::cast<T, double>()(std::numbers::pi * 0.25); }

    /**
     * @brief Validates the current evaluation point x.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return true if x is non-finite, false otherwise.
     */
    bool is_invalid() const override {
        return !utils::helpers<T>::isfinite(this->x) || this->x == utils::cast<T, int>()(0);
    }

    /**
     * @brief Computes the next term in the alternating series expansion.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return T The next term of the series ((-1)^n * x / (2n+1)).
     */
    T next(K n, T& state) const override {
        // Exact rational coefficients; promote before products to avoid index overflow.
        // Partial fractions and harmonic sums: https://dlmf.nist.gov/5.9
        const auto precision = utils::helpers<T>::get_precision(this->x);
        const T k = utils::cast<T, K>()(n, precision) + utils::cast<T, int>()(1, precision);
        state = this->x * utils::math<T>::template minus_one_raised_to_power_n<K>(n) *
                (utils::cast<T, int>()(1, precision)) /
                (utils::cast<T, int>()(2, precision) * k - utils::cast<T, int>()(1, precision));
        return state;
    }
};

}  // namespace series
}  // namespace shanks
#endif
