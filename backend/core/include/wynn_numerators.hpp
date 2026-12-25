#ifndef WYNN_NUMERATORS_HPP
#define WYNN_NUMERATORS_HPP
#pragma once
/**
 * @file wynn_numerators.hpp
 * @brief This file contains various variants of numerators for Wynn-type transformations.
 *
 * For theory, see:
 * Wynn, P. (1956). On a device for computing the eₙ(Sₙ) transformation.
 *   Mathematical Tables and Other Aids to Computation, 10(54), 91-96.
 * Wynn, P. (1962). A comparison technique for the numerical transformation of slowly convergent series based on the use
 * of rational functions. Numerische Mathematik, 4(1), 8-14. Wynn, P. (1964). General Purpose Vector Epsilon Algorithm
 * ALGOL Procedures. Numerische Mathematik, 6(1), 22-36.
 *
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 */

namespace shanks {
namespace numerators {

/**
 * @brief Enum for numerator types to use in Wynn-type transformations.
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 *
 * Determines the type of numerator function used in the transformation:
 * - rho_type: Standard ρ-variant (difference-based)
 * - generalized_type: Generalized variant (order-dependent constant)
 * - gamma_rho_type: Gamma-ρ variant (parameter-dependent)
 */
enum numerator_type {
    rho_type,
    generalized_type,
    gamma_rho_type,
};

/**
 * @brief Abstract base class for numerator functions in Wynn-type transformations.
 *
 * This class defines the interface for calculating numerator components used in
 * various nonlinear sequence transformations, particularly those following
 * the epsilon or rho algorithm frameworks.
 *
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 *
 * @tparam T Floating-point type for series elements (must satisfy AcceptedLike).
 * @tparam K Unsigned integral type for indices and counts (must satisfy UnsignedIntLike).
 */

template <AcceptedLike T, UnsignedIntLike K>
class numerator_base {
public:
    /**
     * @brief Destructor for the base class.
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     */
    virtual ~numerator_base() = default;

    /**
     * @brief Compute the numerator value for Wynn-type transformation.
     *
     * Pure virtual function to be implemented by specific numerator variants.
     *
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @param n Index of the starting term in the series.
     *        Valid values: n >= 0. Determines the position in the series.
     * @param order Order of the transformation (number of terms used).
     *        Valid values: order >= 0. Higher orders use more terms.
     * @param an Constant pointer to the an vector providing term access.
     *        Must be non-null and valid throughout the computation.
     * @param gamma Gamma parameter for parameterized variants.
     *        Meaning depends on the specific variant. Default: 1.0.
     * @param rho Rho parameter for parameterized variants.
     *        Meaning depends on the specific variant. Default: 0.0.
     * @return The computed numerator value for the transformation.
     */
    virtual T operator()(K n, K order, const std::vector<T>& an, T gamma = utils::cast<T, int>()(-1),
                         T rho = utils::cast<T, int>()(1)) const = 0;
};

/**
 * @brief Classic rho numerator for interpolation nodes x_n=n+1.
 *
 * rho_(k+1)^(n) = rho_(k-1)^(n+1) +
 *                 (x_(n+k+1)-x_n)/(rho_k^(n+1)-rho_k^(n)).
 * The node difference is k+1, not a difference of series terms.
 * Weniger (1989), Eq. (6.2-2), https://arxiv.org/pdf/math/0306302.
 * Other node sequences require an explicit node API, not the an argument.
 */
template <AcceptedLike T, UnsignedIntLike K>
class rho_transform : public numerator_base<T, K> {
public:
    T operator()([[maybe_unused]] const K n, const K order, [[maybe_unused]] const std::vector<T>& an,
                 [[maybe_unused]] const T gamma = utils::cast<T, int>()(-1),
                 [[maybe_unused]] const T rho = utils::cast<T, int>()(1)) const override {
        return utils::cast<T, K>()(order);
    }
};

/**
 * @brief Osada generalized rho numerator, alpha=-gamma.
 * https://arxiv.org/pdf/1903.10198, Eq. (2.14); alpha>0 for its theorem.
 *
 * Implements a numerator that is a function of the transformation order:
 * Numerator = order - gamma - 1
 *
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 *
 * @tparam T Floating-point type for series elements.
 * @tparam K Unsigned integral type for indices.
 */
template <typename T, typename K>
class generilized_transform : public numerator_base<T, K> {
public:
    /**
     * @brief Compute the generalized-variant numerator.
     *
     * Implements: numerator = order - gamma - 1
     * This provides a order-dependent constant numerator.
     *
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @param n Unused parameter (maintained for interface consistency).
     * @param order Order of the transformation.
     *        Valid values: order >= 0.
     * @param an Unused parameter (maintained for interface consistency).
     * @param gamma Gamma parameter .
     *        Valid values: finite T. For the Osada convergence theorem use gamma < 0.
     * @param rho Unused parameter (maintained for interface consistency).
     * @return The computed constant: order - gamma - 1.
     */
    T operator()([[maybe_unused]] const K n, const K order, [[maybe_unused]] const std::vector<T>& an,
                 const T gamma = utils::cast<T, int>()(-1),
                 [[maybe_unused]] const T rho = utils::cast<T, int>()(1)) const {
        if (!utils::helpers<T>::isfinite(gamma)) throw std::invalid_argument("gamma must be finite");
        // Convert before subtracting: K is unsigned, so order=0 must not wrap.
        const auto precision = utils::helpers<T>::get_precision(gamma);
        return utils::cast<T, K>()(order, precision) - utils::cast<T, int>()(1, precision) -
               gamma;  // p.377 rhi(gamma)-algorithm [http://servidor.demec.ufpr.br/CFD/bibliografia/MER/Sidi_2003.pdf]
    }
};

/**
 * @brief Gamma-Rho-variant numerator class (parameter-dependent).
 *
 * Implements a numerator that depends on both order and parameters gamma and rho:
 * For even orders: numerator = -gamma + order/(2*rho)
 * For odd orders:  numerator = -gamma + order/(2*rho) + 1
 *
 * This variant provides a flexible parameterized numerator for specialized transformations.
 *
 * Template Parameters:
 * @tparam T Floating-point type for series elements.
 * @tparam K Unsigned integral type for indices.
 * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
 */
template <AcceptedLike T, UnsignedIntLike K>
class gamma_rho_transform : public numerator_base<T, K> {
public:
    /**
     * @brief Compute the gamma-rho-variant numerator.
     *
     * Implements a piecewise definition based on order parity:
     * If order is even: numerator = -gamma + order/(2*rho)
     * If order is odd:  numerator = -gamma + order/(2*rho) + 1
     *
     * @authors Naumov A.U., Lykov D.S., Kreynin R.G.
     * @param n Unused parameter (maintained for interface consistency).
     * @param order Order of the transformation.
     *        Valid values: order >= 0.
     * @param an Unused parameter (maintained for interface consistency).
     * @param gamma Gamma parameter (additive ).
     *        Valid values: finite T; singular tables are rejected by the caller.
     * @param rho Rho parameter (divisor scaling).
     *        Valid values: rho ≠ 0.0 to avoid division by zero.
     * @return The computed parameter-dependent numerator.
     * @throws std::invalid_argument if rho = 0.0.
     */

    T operator()([[maybe_unused]] const K n, const K order, [[maybe_unused]] const std::vector<T>& an,
                 const T gamma = utils::cast<T, int>()(-1), const T rho = utils::cast<T, int>()(1)) const {
        // Legacy parameterized algebraic recurrence. This is not an automatic
        // estimator of the decay exponent. The former citation did not establish
        // that identification; retain the formula for compatibility.
        if (!utils::helpers<T>::isfinite(rho) || rho == utils::cast<T, int>()(0))
            throw std::invalid_argument("rho must be finite and nonzero");
        if (!utils::helpers<T>::isfinite(gamma)) throw std::invalid_argument("gamma must be finite");

        // Add 1 for odd orders (order & 1 checks parity)
        return -gamma +
               utils::cast<T, K>()(order, utils::helpers<T>::get_precision(gamma)) /
                   (utils::cast<T, int>()(2, utils::helpers<T>::get_precision(gamma)) * rho) +
               utils::cast<T, K>()(order & static_cast<K>(1), utils::helpers<T>::get_precision(gamma));
    }
};

}  // namespace numerators
}  // namespace shanks

#endif
