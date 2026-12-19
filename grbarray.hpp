/* Growing bound array. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBARRAY)
#define      INC_GRBARRAY


#include "grbbound.hpp"


// An array of as many elements as the dimension of `Tag`, as it is when this is made,
// indexed by an `grbidx<Tag>`
template <class T, class Tag> using grbarray = bndarray<T, grbbound<Tag>>;


#endif // !defined(INC_GRBARRAY)
