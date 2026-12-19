/* Growing bound timer list. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBTMRLIST)
#define      INC_GRBTMRLIST


#include "grbbound.hpp"
#include "cobtmrlist.hpp"


// A `cobtmrlist` of as many timers as the dimension of `Tag`, as it is when this is made
template <class ID, class Tag, class U>
using grbtmrlist = bndtmrlist<ID, grbbound<Tag>, U>;

// The one with checked indices
template <class ID, class Tag, class U>
using grbcheckedtmrlist = bndtmrlist<ID, grbbound<Tag>, U, true>;

// The ones where which slots hold a timer is kept as a bit each (see `grbhive`)
template <class ID, class Tag, class U>
using grbhivetmrlist = bndtmrlist<ID, grbbound<Tag>, U, false, true>;
template <class ID, class Tag, class U>
using grbcheckedhivetmrlist = bndtmrlist<ID, grbbound<Tag>, U, true, true>;


#endif // !defined(INC_GRBTMRLIST)
