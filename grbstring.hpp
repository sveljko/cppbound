/* Growing bound string. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBSTRING)
#define      INC_GRBSTRING


#include "grbbound.hpp"
#include "cobstring.hpp"


// A `cobstring` whose capacity is the dimension of `Tag`, as it is when this is made, or 255 if
// the dimension is greater than that
template <class Tag>
using grbstring = bndstring<grbbound<Tag>>;


#endif // !defined(INC_GRBSTRING)
