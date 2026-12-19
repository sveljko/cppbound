/* Growing bound least-recently-used cache. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBLRU)
#define      INC_GRBLRU


#include "grbbound.hpp"
#include "coblru.hpp"


// A `coblru` whose capacity is the dimension of `Tag`, as it is when this is made
template <class K, class V, class Tag, class H = std::hash<K>, class E = std::equal_to<K>>
using grblru = bndlru<K, V, grbbound<Tag>, H, E>;

// The one where which slots hold an entry is kept as a bit each (see `grbhive`)
template <class K, class V, class Tag, class H = std::hash<K>, class E = std::equal_to<K>>
using grbhivelru = bndlru<K, V, grbbound<Tag>, H, E, true>;


#endif // !defined(INC_GRBLRU)
