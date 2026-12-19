/* Growing bound timer lean ring. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBTMRLEANRING)
#define      INC_GRBTMRLEANRING


#include "grbbound.hpp"
#include "cobtmrleanring.hpp"


// A `cobtmrleanring` for as many timers as the dimension of `Tag`, as it is when
// this is made. Like there, there is room for one more, and no index of a timer.
template <class ID, class Tag, class U, class NULIFY>
using grbtmrleanring = bndtmrleanring<ID, grbbound<Tag>, U, NULIFY>;


#endif // !defined(INC_GRBTMRLEANRING)
