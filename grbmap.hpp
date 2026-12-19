/* Growing bound map. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBMAP)
#define      INC_GRBMAP


#include "grbbound.hpp"
#include "cobmap.hpp"


// A `cobmap` whose capacity is the dimension of `Tag`, as it is when this is made
template <class K, class V, class Tag, class CMP = cobhlp::less<K>, class RNG = cobhlp::xorshift32>
using grbmap = bndmap<K, V, grbbound<Tag>, CMP, RNG>;

// The one with checked links
template <class K, class V, class Tag, class CMP = cobhlp::less<K>, class RNG = cobhlp::xorshift32>
using grbcheckedmap = bndmap<K, V, grbbound<Tag>, CMP, RNG, true>;

// The ones where which slots hold an element is kept as a bit each (see `grbhive`)
template <class K, class V, class Tag, class CMP = cobhlp::less<K>, class RNG = cobhlp::xorshift32>
using grbhivemap = bndmap<K, V, grbbound<Tag>, CMP, RNG, false, true>;
template <class K, class V, class Tag, class CMP = cobhlp::less<K>, class RNG = cobhlp::xorshift32>
using grbcheckedhivemap = bndmap<K, V, grbbound<Tag>, CMP, RNG, true, true>;


#endif // !defined(INC_GRBMAP)
