/* Growing bound matrix. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBMATRIX)
#define      INC_GRBMATRIX


#include "grbbound.hpp"
#include "cobmatrix.hpp"


// A `cobmatrix` whose rows and columns are as many as the dimensions of the tags, as it is when this is made
template <class T, class RowTag, class ColumnTag>
using grbmatrix = bndmatrix<T, grbbound<RowTag>, grbbound<ColumnTag>>;


#endif // !defined(INC_GRBMATRIX)
