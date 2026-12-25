#ifndef ONE_THIRD_PI_SQUARED_M_NINE_ITERATOR_HPP
#define ONE_THIRD_PI_SQUARED_M_NINE_ITERATOR_HPP
#pragma once

#include <numbers>

#include "../series_base.hpp"

/**
 * @file one_third_pi_squared_m_nine_iterator.hpp
 * @brief Iterator for the series expansion related to x * (pi^2 - 9) / 3.
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 */

namespace shanks {
namespace series {

/**
 * @brief Series iterator for the function f(x) = x * (pi^2 - 9) / 3.
 *
 * This class implements a specific series expansion whose analytic sum is
 * x * (pi^2 - 9) / 3.
 *
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 * @tparam T Floating-point type for series elements (AcceptedLike).
 * @tparam K Unsigned integral type for indexing (UnsignedIntLike).
 */
template <AcceptedLike T, UnsignedIntLike K>
class one_third_pi_squared_m_nine_iterator final : public series_base_succ<T, K> {
public:
    /**
     * @brief Default constructor for one_third_pi_squared_m_nine_iterator.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     */
    explicit one_third_pi_squared_m_nine_iterator(T x) : series_base_succ<T, K>(x) {
        if (this->is_invalid()) throw std::invalid_argument("Invalid series argument");
    }

    /**
     * @brief Retrieves the analytic sum of the series (x * (pi^2 - 9) / 3).
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @return T The value of x * (pi^2 - 9) / 3.
     */
    T get_sum() const override {
        const size_t precision = utils::helpers<T>::get_precision(this->x);
        return this->x *
               (utils::cast<T, double>()(std::numbers::pi, precision) *
                    utils::cast<T, double>()(std::numbers::pi, precision) -
                utils::cast<T, int>()(9, precision)) /
               utils::cast<T, int>()(3, precision);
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
        state = this->x * (utils::cast<T, int>()(1, precision)) /
                (k * k * (k + utils::cast<T, int>()(1, precision)) * (k + utils::cast<T, int>()(1, precision)));
        return state;
    }
};

}  // namespace series
}  // namespace shanks
#endif
