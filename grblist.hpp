/* Growing bound doubly linked list. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBLIST)
#define      INC_GRBLIST


#include "grbbound.hpp"
#include "coblist.hpp"


// A `coblist` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag>
using grblist = bndlist<T, grbbound<Tag>>;

// The one with checked links
template <class T, class Tag>
using grbcheckedlist = bndlist<T, grbbound<Tag>, true>;

// The ones where which slots hold an element is kept as a bit each (see `grbhive`)
template <class T, class Tag>
using grbhivelist = bndlist<T, grbbound<Tag>, false, true>;
template <class T, class Tag>
using grbcheckedhivelist = bndlist<T, grbbound<Tag>, true, true>;


#endif // !defined(INC_GRBLIST)
