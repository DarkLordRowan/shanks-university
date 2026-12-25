#ifndef THREE_MINUS_PI_ITERATOR_HPP
#define THREE_MINUS_PI_ITERATOR_HPP
#pragma once

#include <numbers>

#include "../series_base.hpp"

/**
 * @file three_minus_pi_iterator.hpp
 * @brief Iterator for a specific series expansion summing to x * (3 - pi).
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 */

namespace shanks {
namespace series {

/**
 * @brief Series iterator for the scaled constant function f(x) = x * (3 - pi).
 *
 * This class implements a specific series expansion whose analytic sum is
 * x * (3 - pi).
 *
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 * @tparam T Floating-point type for series elements (AcceptedLike).
 * @tparam K Unsigned integral type for indexing (UnsignedIntLike).
 */
template <AcceptedLike T, UnsignedIntLike K>
class three_minus_pi_iterator final : public series_base_succ<T, K> {
public:
    /**
     * @brief Default constructor for three_minus_pi_iterator.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     */
    explicit three_minus_pi_iterator(T x) : series_base_succ<T, K>(x) {
        if (this->is_invalid()) throw std::invalid_argument("Invalid series argument");
    }

    /**
     * @brief Retrieves the analytic sum of the series.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return T The value of x * (3 - pi).
     */
    T get_sum() const override {
        const auto precision = utils::helpers<T>::get_precision(this->x);
        const T one = utils::cast<T, int>()(1, precision);
        const T pi = utils::cast<T, int>()(4, precision) * utils::math<T>::atan(one);
        return this->x * (utils::cast<T, int>()(3, precision) - pi);
    }

    /**
     * @brief Validates the current evaluation point x.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return true if x is non-finite, false otherwise.
     */
    bool is_invalid() const override {
        return !utils::helpers<T>::isfinite(this->x) || this->x == utils::cast<T, int>()(0);
    }

    /**
     * @brief Computes the next term in the series expansion.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return T The next term of the series.
     */
    T next(K n, T& state) const override {
        // Exact rational coefficients; promote before products to avoid index overflow.
        // Partial fractions and harmonic sums: https://dlmf.nist.gov/5.9
        const auto precision = utils::helpers<T>::get_precision(this->x);
        const T k = utils::cast<T, K>()(n, precision) + utils::cast<T, int>()(1, precision);
        state = this->x * utils::math<T>::template minus_one_raised_to_power_n<K>(n) *
                (-utils::cast<T, int>()(1, precision)) /
                (k * (k + utils::cast<T, int>()(1, precision)) *
                 (utils::cast<T, int>()(2, precision) * k + utils::cast<T, int>()(1, precision)));
        return state;
    }
};

}  // namespace series
}  // namespace shanks
#endif
