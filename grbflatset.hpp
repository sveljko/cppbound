/* Growing bound flat set. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBFLATSET)
#define      INC_GRBFLATSET


#include "grbbound.hpp"
#include "cobflatset.hpp"


// A `cobflatset` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag, class CMP = cobhlp::less<T>>
using grbflatset = bndflatset<T, grbbound<Tag>, CMP>;


#endif // !defined(INC_GRBFLATSET)
