/* Growing bound singly linked list. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBFWDLIST)
#define      INC_GRBFWDLIST


#include "grbbound.hpp"
#include "cobfwdlist.hpp"


// A `cobfwdlist` whose capacity is the dimension of `Tag`, as it is when this is made
template <class T, class Tag>
using grbfwdlist = bndfwdlist<T, grbbound<Tag>>;

// The one with checked links
template <class T, class Tag>
using grbcheckedfwdlist = bndfwdlist<T, grbbound<Tag>, true>;

// The ones where which slots hold an element is kept as a bit each (see `grbhive`)
template <class T, class Tag>
using grbhivefwdlist = bndfwdlist<T, grbbound<Tag>, false, true>;
template <class T, class Tag>
using grbcheckedhivefwdlist = bndfwdlist<T, grbbound<Tag>, true, true>;


#endif // !defined(INC_GRBFWDLIST)
