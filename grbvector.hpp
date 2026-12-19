/* Growing bound vector. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBVECTOR)
#define      INC_GRBVECTOR


#include "grbbound.hpp"
#include "cobvector.hpp"


// A `cobvector` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag>
using grbvector = bndvector<T, grbbound<Tag>>;


#endif // !defined(INC_GRBVECTOR)
