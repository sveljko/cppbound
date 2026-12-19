/* Growing bound timer wheel. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBTMRWHEEL)
#define      INC_GRBTMRWHEEL


#include "grbbound.hpp"
#include "cobtmrwheel.hpp"


// A `cobtmrwheel` for as many timers as the dimension of `Tag`, as it is when
// this is made. Like there, each spoke has room for twice its share of them.
template <class ID, class Tag, class U, unsigned SPOKES>
using grbtmrwheel = bndtmrwheel<ID, grbbound<atbpart<Tag, 2, SPOKES>>, U, SPOKES>;

// The one with checked indices
template <class ID, class Tag, class U, unsigned SPOKES>
using grbcheckedtmrwheel = bndtmrwheel<ID, grbbound<atbpart<Tag, 2, SPOKES>>, U, SPOKES, true>;

// The ones where which slots hold a timer is kept as a bit each (see `grbhive`)
template <class ID, class Tag, class U, unsigned SPOKES>
using grbhivetmrwheel = bndtmrwheel<ID, grbbound<atbpart<Tag, 2, SPOKES>>, U, SPOKES, false, true>;
template <class ID, class Tag, class U, unsigned SPOKES>
using grbcheckedhivetmrwheel = bndtmrwheel<ID, grbbound<atbpart<Tag, 2, SPOKES>>, U, SPOKES, true, true>;


#endif // !defined(INC_GRBTMRWHEEL)
