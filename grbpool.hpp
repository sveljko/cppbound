/* Growing bound object pool. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBPOOL)
#define      INC_GRBPOOL


#include "grbbound.hpp"
#include "cobpool.hpp"


// A `cobpool` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag>
using grbpool = bndpool<T, grbbound<Tag>>;

// The one with checked handles
template <class T, class Tag>
using grbcheckedpool = bndpool<T, grbbound<Tag>, true>;

// The pool that is good at going over its objects, and the one that also has checked handles
template <class T, class Tag>
using grbhive = bndpool<T, grbbound<Tag>, false, true>;
template <class T, class Tag>
using grbcheckedhive = bndpool<T, grbbound<Tag>, true, true>;


#endif // !defined(INC_GRBPOOL)
