/* Growing bound hash table. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBHASH)
#define      INC_GRBHASH


#include "grbbound.hpp"
#include "cobhash.hpp"


// A `cobhash` whose capacity is the dimension of `Tag`, as it is when this is made
template <class K, class V, class Tag, class H = std::hash<K>, class E = std::equal_to<K>>
using grbhash = bndhash<K, V, grbbound<Tag>, H, E>;


#endif // !defined(INC_GRBHASH)
