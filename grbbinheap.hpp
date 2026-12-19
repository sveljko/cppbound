/* Growing bound binary heap. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBBINHEAP)
#define      INC_GRBBINHEAP


#include "grbbound.hpp"
#include "cobbinheap.hpp"


// A `cobbinheap` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag, class CMP = cobhlp::less<T>>
using grbbinheap = bndbinheap<T, grbbound<Tag>, CMP>;


#endif // !defined(INC_GRBBINHEAP)
