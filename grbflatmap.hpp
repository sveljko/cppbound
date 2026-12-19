/* Growing bound flat map. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBFLATMAP)
#define      INC_GRBFLATMAP


#include "grbbound.hpp"
#include "cobflatmap.hpp"


// A `cobflatmap` whose capacity is the dimension of `Tag`, as it is when this is made
template <class K, class V, class Tag, class CMP = cobhlp::less<K>>
using grbflatmap = bndflatmap<K, V, grbbound<Tag>, CMP>;


#endif // !defined(INC_GRBFLATMAP)
