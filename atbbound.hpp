/* What the allocation time bound containers are built on. For documentation, see README.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_ATBBOUND)
#define      INC_ATBBOUND

#include "atbdim.hpp"
#include "bndheap.hpp"

namespace cobhlp {
template <class Tag> struct atbway {
    using index     = atbidx<Tag>;    // what the user indexes with: always a slot
    struct hold {
        static hold idle() noexcept { return {}; }    // the dimension never changes: nothing to keep
    };
    static std::size_t size() noexcept { return atbdim<Tag>::get(); }
};
} // namespace cobhlp

template <class Tag> using atbbound = cobhlp::heapbound<cobhlp::atbway<Tag>>;

#endif // !defined(INC_ATBBOUND)
