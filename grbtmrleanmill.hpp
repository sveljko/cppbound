/* Growing bound timer lean mill. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBTMRLEANMILL)
#define      INC_GRBTMRLEANMILL


#include "grbbound.hpp"
#include "cobtmrleanmill.hpp"


// A `cobtmrleanmill` for as many timers as the dimension of `Tag`, as it is when
// this is made. Like there, each spoke has room for its share of them and one more;
// if there are no more timers than spokes, there is no room at all.
template <class ID, class Tag, class U, class NULIFY, unsigned LVL = 5, unsigned DIM = 64>
using grbtmrleanmill = bndtmrleanmill<ID, grbbound<atbpart<Tag, 1, LVL * DIM, 1, LVL * DIM + 1>>, U, NULIFY, LVL, DIM>;

// The one with checked indices
template <class ID, class Tag, class U, class NULIFY, unsigned LVL = 5, unsigned DIM = 64>
using grbcheckedtmrleanmill =
    bndtmrleanmill<ID, grbbound<atbpart<Tag, 1, LVL * DIM, 1, LVL * DIM + 1>>, U, NULIFY, LVL, DIM, true>;


#endif // !defined(INC_GRBTMRLEANMILL)
