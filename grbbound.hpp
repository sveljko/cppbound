/* What the growing bound containers are built on. For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBBOUND)
#define      INC_GRBBOUND

#include "grbdim.hpp"
#include "bndheap.hpp"

namespace cobhlp {
template <class Tag> struct grbway {
    using index = grbidx<Tag>;
    using hold  = grbhold<Tag>;
    static std::size_t size() noexcept { return grbdim<Tag>::get(); }
};
} // namespace cobhlp

template <class Tag> using grbbound = cobhlp::heapbound<cobhlp::grbway<Tag>>;

#endif // !defined(INC_GRBBOUND)
