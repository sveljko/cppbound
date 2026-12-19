/* Growing bound queue between two threads. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBSPSC)
#define      INC_GRBSPSC


#include "grbbound.hpp"
#include "cobspsc.hpp"


// A `cobspsc` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag>
using grbspsc = bndspsc<T, grbbound<Tag>>;


#endif // !defined(INC_GRBSPSC)
