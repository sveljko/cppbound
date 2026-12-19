/* Growing bound skiplist. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBSKIPLIST)
#define      INC_GRBSKIPLIST


#include "grbbound.hpp"
#include "cobskiplist.hpp"


// A `cobskiplist` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag, class CMP = cobhlp::less<T>, class RNG = cobhlp::xorshift32>
using grbskiplist = bndskiplist<T, grbbound<Tag>, CMP, RNG>;

// The one with checked links
template <class T, class Tag, class CMP = cobhlp::less<T>, class RNG = cobhlp::xorshift32>
using grbcheckedskiplist = bndskiplist<T, grbbound<Tag>, CMP, RNG, true>;

// The ones where which slots hold an element is kept as a bit each (see `grbhive`)
template <class T, class Tag, class CMP = cobhlp::less<T>, class RNG = cobhlp::xorshift32>
using grbhiveskiplist = bndskiplist<T, grbbound<Tag>, CMP, RNG, false, true>;
template <class T, class Tag, class CMP = cobhlp::less<T>, class RNG = cobhlp::xorshift32>
using grbcheckedhiveskiplist = bndskiplist<T, grbbound<Tag>, CMP, RNG, true, true>;


#endif // !defined(INC_GRBSKIPLIST)
