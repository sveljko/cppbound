/* Growing bound map on a balanced search tree. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBTREEMAP)
#define      INC_GRBTREEMAP


#include "grbbound.hpp"
#include "cobtreemap.hpp"


// A `cobtreemap` whose capacity is the dimension of `Tag`, as it is when this is made
template <class K, class V, class Tag, class CMP = cobhlp::less<K>>
using grbtreemap = bndtreemap<K, V, grbbound<Tag>, CMP>;

// The one with checked links
template <class K, class V, class Tag, class CMP = cobhlp::less<K>>
using grbcheckedtreemap = bndtreemap<K, V, grbbound<Tag>, CMP, true>;

// The ones where which slots hold an element is kept as a bit each (see `grbhive`)
template <class K, class V, class Tag, class CMP = cobhlp::less<K>>
using grbhivetreemap = bndtreemap<K, V, grbbound<Tag>, CMP, false, true>;
template <class K, class V, class Tag, class CMP = cobhlp::less<K>>
using grbcheckedhivetreemap = bndtreemap<K, V, grbbound<Tag>, CMP, true, true>;


#endif // !defined(INC_GRBTREEMAP)
