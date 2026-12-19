/* Growing bound ring buffer. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBRING)
#define      INC_GRBRING


#include "grbbound.hpp"
#include "cobring.hpp"


// A `cobring` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag>
using grbring = bndring<T, grbbound<Tag>>;


#endif // !defined(INC_GRBRING)
