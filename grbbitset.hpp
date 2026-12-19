/* Growing bound bitset. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBBITSET)
#define      INC_GRBBITSET


#include "grbbound.hpp"
#include "cobbitset.hpp"


// A `cobbitset` whose capacity is the dimension of `Tag`, as it is when this is made
template <class Tag>
using grbbitset = bndbitset<grbbound<Tag>>;


#endif // !defined(INC_GRBBITSET)
