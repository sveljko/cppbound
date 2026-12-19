/* Growing bound: the dimension, the index and the hold.
 * For documentation, see grbdim.md.
 * (C) Srdjan Veljkovic
 * License: MIT (see LICENSE)
 */

#if !defined(INC_GRBDIM)
#define      INC_GRBDIM


#include "atbdim.hpp"

#include <atomic>
#include <compare>
#include <cstddef>
#include <iterator>


// The dimension that belongs to Tag, which can grow - but only while nothing
// holds it: no container of the tag is alive (and no `grbhold`). It never
// gets smaller. So:
//  * while a container lives, the dimension is what it was when it was made;
//  * an index, whenever it was made, is less than the dimension is now.
// It is 0 until it is grown.
template <class Tag> class grbdim {
    // `held` is the number of holds, or `busy` while the dimension is being
    // changed. The dimension is written only while `busy`, and a hold is not
    // taken while `busy`, so whoever has a hold reads what does not change.
    static constexpr std::size_t           busy = ~std::size_t{ 0 };
    static inline std::atomic<std::size_t> n{ 0 };
    static inline std::atomic<std::size_t> held{ 0 };

public:
    // Makes the dimension at least `x`. True if it is that now: it already
    // was, or it was grown. False, with nothing changed, if it would have to
    // grow while something holds it.
    static bool grow(std::size_t x) noexcept
    {
        if (x == busy) {
            return false;       // a container has one slot more than the dimension
        }
        for (;;) {
            if (x <= n.load()) {
                return true;
            }
            std::size_t was = 0;
            if (held.compare_exchange_weak(was, busy)) {
                if (x > n.load()) {
                    n.store(x);
                }
                held.store(0);
                return true;
            }
            if ((was != busy) && (was != 0)) {
                return false;
            }
            // Someone else is growing it right now (or the exchange failed for
            // no reason): look again
        }
    }
    static std::size_t get() noexcept { return n.load(); }
    // Whether something holds the dimension, so that it can not grow
    static bool held_now() noexcept { return held.load() != 0; }

    // What `grbhold` does; not for use otherwise
    static void hold() noexcept
    {
        std::size_t was = held.load();
        for (;;) {
            if (was == busy) {
                was = held.load();      // being grown; that is over in a moment
            }
            else if (held.compare_exchange_weak(was, was + 1)) {
                return;
            }
        }
    }
    static void release() noexcept { held.fetch_sub(1); }
};


// The dimension of a tag that is worked out from another (see `atbpart` in
// atbdim.hpp): it grows as that of `Tag` does, and holding it holds that one.
// As it is divided first, it does not get smaller when that of `Tag` grows.
template <class Tag, std::size_t NUM, std::size_t DEN, std::size_t ADD, std::size_t MIN>
class grbdim<atbpart<Tag, NUM, DEN, ADD, MIN>> {
public:
    static bool        grow(std::size_t x) noexcept { return x <= get(); }
    static std::size_t get() noexcept
    {
        const std::size_t n = grbdim<Tag>::get();
        return (n < MIN) ? 0 : n / DEN * NUM + ADD;
    }
    static bool held_now() noexcept { return grbdim<Tag>::held_now(); }
    static void hold() noexcept { grbdim<Tag>::hold(); }
    static void release() noexcept { grbdim<Tag>::release(); }
};


// For as long as one of these lives, the dimension of `Tag` does not change.
// Every `grb` container has one for each block of its storage, which is
// what keeps the dimension as it was when the container was made. Have one
// of your own around what you sized by the dimension yourself.
template <class Tag> class grbhold {
    bool on;

    explicit grbhold(bool on_) noexcept : on(on_) {}

public:
    grbhold() noexcept : on(true) { grbdim<Tag>::hold(); }
    grbhold(grbhold const& x) noexcept : on(x.on)
    {
        if (on) {
            grbdim<Tag>::hold();
        }
    }
    // Each keeps what it has
    grbhold& operator=(grbhold const&) noexcept { return *this; }
    ~grbhold()
    {
        if (on) {
            grbdim<Tag>::release();
        }
    }
    // One that holds nothing: for what lives forever and has no room anyway
    static grbhold idle() noexcept { return grbhold{ false }; }
    bool            holds() const noexcept { return on; }
};


// An index that is valid for every container of the tag that is alive, and
// that will ever be: it is less than the dimension was when it was made, the
// dimension only grows, and a container has as many slots as the dimension is
// while it lives. There is no default constructor and no public constructor
// from an integer.
template <class Tag> class grbidx {
    std::size_t i;
    constexpr explicit grbidx(std::size_t x) : i(x) {}

public:
    template <template <class> class V> static V<grbidx> be(std::size_t x)
    {
        if (x < grbdim<Tag>::get()) {
            return grbidx{ x };
        }
        return {};
    }
    template <template <class> class V> static V<grbidx> first() { return be<V>(0); }
    template <template <class> class V> static V<grbidx> last()
    {
        const std::size_t n = grbdim<Tag>::get();
        return (n > 0) ? be<V>(n - 1) : V<grbidx>{};
    }
    bool advance()
    {
        if (i + 1 < grbdim<Tag>::get()) {
            ++i;
            return true;
        }
        return false;
    }
    bool ebb()
    {
        if (i > 0) {
            --i;
            return true;
        }
        return false;
    }
    constexpr std::size_t get() const { return i; }
    constexpr auto operator<=>(grbidx const&) const = default;

    // for (auto i : grbidx<Tag>::range())
    // The range is of the indices there are when it is made
    class walk {
        std::size_t n = grbdim<Tag>::get();

    public:
        class iterator {
            std::size_t pos = 0;
            friend class walk;
            explicit iterator(std::size_t p) : pos(p) {}

        public:
            using value_type        = grbidx;
            using difference_type   = std::ptrdiff_t;
            using pointer           = void;
            using reference         = grbidx;
            using iterator_category = std::input_iterator_tag;

            iterator() = default;

            iterator& operator++()
            {
                ++pos;
                return *this;
            }
            iterator operator++(int)
            {
                iterator t = *this;
                ++pos;
                return t;
            }
            grbidx operator*() const { return grbidx{ pos }; }
            bool    operator==(iterator const& x) const { return pos == x.pos; }
        };

        iterator begin() const { return iterator{ 0 }; }
        iterator end() const { return iterator{ n }; }
    };
    static walk range() { return walk{}; }
};


#endif // !defined(INC_GRBDIM)
