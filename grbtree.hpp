/* Growing bound balanced search tree. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBTREE)
#define      INC_GRBTREE


#include "grbbound.hpp"
#include "cobtree.hpp"


// A `cobtree` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag, class CMP = cobhlp::less<T>>
using grbtree = bndtree<T, grbbound<Tag>, CMP>;

// The one with checked links
template <class T, class Tag, class CMP = cobhlp::less<T>>
using grbcheckedtree = bndtree<T, grbbound<Tag>, CMP, true>;

// The ones where which slots hold an element is kept as a bit each (see `grbhive`)
template <class T, class Tag, class CMP = cobhlp::less<T>>
using grbhivetree = bndtree<T, grbbound<Tag>, CMP, false, true>;
template <class T, class Tag, class CMP = cobhlp::less<T>>
using grbcheckedhivetree = bndtree<T, grbbound<Tag>, CMP, true, true>;


#endif // !defined(INC_GRBTREE)
