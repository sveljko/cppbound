// What is particular to the `grb` containers: the dimension that grows while
// nothing holds it. That they are containers like the others is checked by
// the tests of the `atb` ones (see grbtesthelp.hpp).
#include "grbarray.hpp"
#include "grbbitset.hpp"
#include "grbhash.hpp"
#include "grblist.hpp"
#include "grbmap.hpp"
#include "grbmatrix.hpp"
#include "grbpool.hpp"
#include "grbring.hpp"
#include "grbspsc.hpp"
#include "grbtmrlist.hpp"
#include "grbtmrmill.hpp"
#include "grbtmrwheel.hpp"
#include "grbvector.hpp"

#include "cobtesthelp.hpp"
#include "perhaps.hpp"

#include <atomic>
#include <chrono>
#include <memory>
#include <optional>
#include <thread>
#include <vector>

using namespace std::chrono_literals;
using ms = std::chrono::milliseconds;

template <int K> struct tg {};      // a tag for each test

static_assert(std::is_same_v<grbvector<int, tg<0>>::index, grbidx<tg<0>>>);
static_assert(std::is_same_v<grbbitset<tg<0>>::index, grbidx<tg<0>>>);
// An index is made by a checked function only, and that of one tag is not that of another
static_assert(!std::is_default_constructible_v<grbidx<tg<0>>>);
static_assert(!std::is_constructible_v<grbidx<tg<0>>, std::size_t>);
static_assert(!std::is_constructible_v<grbidx<tg<0>>, grbidx<tg<1>>>);
static_assert(!std::is_constructible_v<grbidx<tg<0>>, atbidx<tg<0>>>);
static_assert(std::random_access_iterator<grbvector<int, tg<0>>::I>);
static_assert(std::bidirectional_iterator<grblist<int, tg<0>>::I>);

template <class Tag> grbidx<Tag> at(std::size_t i)
{
    auto idx = grbidx<Tag>::template be<std::optional>(i);
    CHECK(idx.has_value());
    return *idx;
}

// How many go in, when more than `most` are tried
template <class F> std::size_t fits(std::size_t most, F put)
{
    std::size_t n = 0;
    for (std::size_t i = 0; i < most + 3; ++i) {
        n += put(static_cast<int>(i)) ? 1 : 0;
    }
    return n;
}

// It grows while nothing holds it, and only then; it never gets smaller
void dimension()
{
    using d   = grbdim<tg<0>>;
    using vec = grbvector<int, tg<0>>;
    CHECK(d::get() == 0 && !d::held_now());
    {
        vec none;       // made before it was grown: no room
        CHECK(!none.emplace_back(1) && none.max_size() == 0 && none.empty());
        CHECK(d::held_now() && d::grow(0) && !d::grow(1) && d::get() == 0);
    }
    CHECK(!d::held_now());
    CHECK(d::grow(5) && d::get() == 5);
    CHECK(d::grow(3) && d::grow(0) && d::get() == 5);
    CHECK(!d::grow(~std::size_t{ 0 }) && d::get() == 5);
    {
        vec v;
        CHECK(v.max_size() == 5 && d::held_now());
        CHECK(d::grow(5) && d::grow(2) && !d::grow(6) && d::get() == 5);
        CHECK(fits(5, [&](int x) { return static_cast<bool>(v.emplace_back(x)); }) == 5);
    }
    CHECK(!d::held_now() && d::grow(6) && d::get() == 6);

    // A copy is a container too, and so is what is "moved" to
    auto a = std::make_unique<vec>();
    auto b = std::make_unique<vec>(*a);
    a.reset();
    CHECK(d::held_now() && !d::grow(7));
    auto c = std::make_unique<vec>(std::move(*b));
    b.reset();
    CHECK(!d::grow(7) && c->max_size() == 6);
    // Assigning makes no container
    {
        vec x;
        *c = x;
    }
    c.reset();
    CHECK(!d::held_now() && d::grow(7) && d::get() == 7);
    vec last;
    CHECK(last.max_size() == 7);
}

// An index made when the dimension was smaller is good for what is made later
void indices()
{
    using d = grbdim<tg<1>>;
    CHECK(!grbidx<tg<1>>::be<std::optional>(0).has_value() && !grbidx<tg<1>>::first<std::optional>().has_value());
    CHECK(d::grow(4));
    const auto third = at<tg<1>>(3);
    CHECK(!grbidx<tg<1>>::be<std::optional>(4).has_value() && (grbidx<tg<1>>::last<std::optional>() == third));
    {
        grbarray<int, tg<1>> a;
        a.fill(0);
        a.set(third, 7);
        CHECK(a.size() == 4 && a.get(third) == 7 && !a.maybe_set(4, 1));
    }
    CHECK(d::grow(9));
    grbarray<int, tg<1>> b;
    b.fill(0);
    b.set(third, 1);
    b.set(at<tg<1>>(8), 2);
    CHECK(b.size() == 9 && b.get(third) == 1 && b.get(at<tg<1>>(8)) == 2 && !b.maybe_set(9, 1));
    CHECK(!grbidx<tg<1>>::be<std::optional>(9).has_value() && (grbidx<tg<1>>::last<std::optional>() == at<tg<1>>(8)));
    std::size_t seen = 0;
    for (auto i : grbidx<tg<1>>::range()) {
        CHECK(i.get() == seen);
        b.set(i, static_cast<int>(seen++));
    }
    CHECK(seen == 9);
    auto i = third;
    std::size_t steps = 0;
    while (i.advance()) {
        ++steps;
    }
    CHECK(steps == 5 && i.get() == 8 && !i.advance() && i.ebb() && i.get() == 7);
    CHECK(third < i && third == at<tg<1>>(3));
}

// A hold of one's own
void holds()
{
    using d = grbdim<tg<2>>;
    CHECK(d::grow(2));
    {
        grbhold<tg<2>> h;
        CHECK(h.holds() && d::held_now() && !d::grow(3) && d::grow(2));
        {
            auto h2 = h;
            grbhold<tg<2>> h3;
            h3 = h;
            CHECK(h2.holds() && h3.holds());
        }
        CHECK(d::held_now() && !d::grow(3));
    }
    CHECK(!d::held_now());
    {
        auto idle = grbhold<tg<2>>::idle();
        auto too  = idle;
        CHECK(!idle.holds() && !too.holds() && !d::held_now() && d::grow(3));
    }
    CHECK(!d::held_now() && d::get() == 3);
}

// Each is as big as the dimension is when it is made, and holds it
void containers()
{
    using T = tg<3>;
    using d = grbdim<T>;
    for (std::size_t n : { std::size_t{ 6 }, std::size_t{ 6 }, std::size_t{ 11 }, std::size_t{ 70 } }) {
        CHECK(!d::held_now() && d::grow(n) && d::get() == n);
        grbvector<int, T>     v;
        grblist<int, T>       l;
        grbpool<int, T>       p;
        grbring<int, T>       r;
        grbhash<int, int, T>  h;
        grbmap<int, int, T>   m;
        grbbitset<T>          b;
        grbspsc<int, T>       q;
        grbtmrlist<int, T, ms> t;
        CHECK(d::held_now() && !d::grow(n + 1));
        CHECK(fits(n, [&](int x) { return static_cast<bool>(v.emplace_back(x)); }) == n && v.size() == n && v.max_size() == n);
        CHECK(fits(n, [&](int x) { return static_cast<bool>(l.push_back(x)); }) == n && l.size() == n && l.max_size() == n);
        CHECK(fits(n, [&](int x) { return p.make(x) != p.nil; }) == n && p.full() && p.max_size() == n);
        CHECK(fits(n, [&](int x) { return static_cast<bool>(r.push_back(x)); }) == n && r.full());
        CHECK(fits(n, [&](int x) { return static_cast<bool>(h.insert(x, x)); }) == n && h.size() == n);
        fits(n, [&](int x) { m.emplace(x, x); return true; });
        CHECK(m.size() == n);
        CHECK(b.size() == n && b.none());
        b.set();
        CHECK(b.count() == n && b.all());
        for (std::size_t i = 0; i < n + 3; ++i) {
            t.start(static_cast<int>(i), ms{ 5 + i });
        }
        std::size_t expired = 0;
        t.process_expired(1000ms, [&](int) { ++expired; });
        CHECK(expired == n && t.empty());
        // what is in the last slot is there, and can be got at
        CHECK(v.get(at<T>(n - 1)) == static_cast<int>(n - 1) && l.back<std::optional>() == static_cast<int>(n - 1));
    }
    CHECK(!d::held_now());

    // A matrix holds both of its dimensions
    using R = tg<4>;
    using C = tg<5>;
    CHECK(grbdim<R>::grow(2) && grbdim<C>::grow(3));
    {
        grbmatrix<int, R, C> mx;
        mx.fill(1);
        CHECK(mx.size() == 6 && grbdim<R>::held_now() && grbdim<C>::held_now());
        CHECK(!grbdim<R>::grow(3) && !grbdim<C>::grow(4));
        CHECK(mx.maybe_set(1, 2, 5) && !mx.maybe_set(2, 0, 5) && !mx.maybe_set(0, 3, 5));
    }
    CHECK(grbdim<R>::grow(3) && !grbdim<C>::held_now());
    grbmatrix<int, R, C> bigger;
    bigger.fill(1);
    CHECK(bigger.size() == 9 && bigger.maybe_set(2, 2, 5));
}

// What is put in is constructed then, and destroyed when taken out or with the container
void lifetimes()
{
    using T = tg<6>;
    counted::alive = 0;
    for (std::size_t n : { std::size_t{ 4 }, std::size_t{ 9 } }) {
        CHECK(grbdim<T>::grow(n));
        grbvector<counted, T> v;
        grblist<counted, T>   l;
        CHECK(counted::alive == 0);
        for (std::size_t i = 0; i < n + 2; ++i) {
            v.emplace_back(static_cast<int>(i));
            l.emplace_back(static_cast<int>(i));
        }
        CHECK(counted::alive == static_cast<int>(2 * n));
        {
            auto v2 = v;
            auto l2 = l;
            CHECK(counted::alive == static_cast<int>(4 * n));
            v.clear();
        }
        CHECK(counted::alive == static_cast<int>(n));
    }
    CHECK(counted::alive == 0 && !grbdim<T>::held_now());
}

// A dimension worked out from another: it grows as that one does, and what is
// of it holds that one
void parts()
{
    using T    = tg<7>;
    using part = atbpart<T, 2, 4>;      // what a spoke of a wheel of 4 has
    CHECK(grbdim<part>::get() == 0 && grbdim<part>::grow(0) && !grbdim<part>::grow(1));
    for (std::size_t n : { std::size_t{ 16 }, std::size_t{ 40 } }) {
        CHECK(grbdim<T>::grow(n) && grbdim<part>::get() == n / 2 && !grbdim<part>::held_now());
        CHECK(grbdim<part>::grow(n / 2) && !grbdim<part>::grow(n / 2 + 1) && grbdim<T>::get() == n);
        grbtmrwheel<int, T, ms, 4> w;
        CHECK(grbdim<T>::held_now() && grbdim<part>::held_now() && !grbdim<T>::grow(n + 1));
        // all in the same spoke
        for (std::size_t i = 0; i < n; ++i) {
            w.start(static_cast<int>(i), 6ms);
        }
        std::size_t expired = 0;
        w.process_expired(100ms, [&](int) { ++expired; });
        CHECK(expired == n / 2);
        grbarray<int, part> a;
        CHECK(a.size() == n / 2);
    }
    CHECK(!grbdim<T>::held_now());

    // A mill of no more timers than spokes has no room; grown, it has
    using M = tg<8>;
    CHECK(grbdim<M>::grow(24));
    {
        grbtmrmill<int, M, ms, 3, 8> few;
        grbtmrmill<int, M, ms, 3, 8, true> exact;
        CHECK(!few.start(1, 5ms).valid() && exact.start(1, 5ms).valid() && grbdim<M>::held_now());
    }
    CHECK(grbdim<M>::grow(48));
    grbtmrmill<int, M, ms, 3, 8> mill;
    CHECK(mill.start(1, 5ms).valid());
    int expired = 0;
    mill.process_expired(10ms, [&](int id) { expired += id; });
    CHECK(expired == 1);
}

// The timer list, as it is used where the number of timers is known when a job starts
void timers()
{
    using T = tg<9>;
    struct key {
        int  owner = 0;
        int  mark  = 0;
        bool operator==(key const&) const = default;
    };
    CHECK(grbdim<T>::grow(6));
    {
        grbtmrlist<key, T, ms> t;
        for (int i = 1; i <= 6; ++i) {
            t.start({ i % 2, i }, ms{ 10 * i });
        }
        CHECK(t.first_remaining() == 10ms);
        // every timer of an owner at once; the others expire when they should
        CHECK(t.stop_if([](key const& k) { return k.owner == 0; }) == 3);
        CHECK(t.stop_if([](key const& k) { return k.owner == 0; }) == 0);
        std::vector<int> expired;
        auto             note = [&](key const& k) { expired.push_back(k.mark); };
        t.process_expired(9ms, note);
        CHECK(expired.empty() && t.first_remaining() == 1ms);
        t.process_expired(21ms, note);
        CHECK((expired == std::vector<int>{ 1, 3 }) && t.first_remaining() == 20ms);
        t.process_expired(20ms, note);
        CHECK((expired == std::vector<int>{ 1, 3, 5 }) && t.empty());
        CHECK(t.stop_if([](key const&) { return true; }) == 0);
        t.start({ 1, 7 }, 5ms);
        t.start({ 1, 8 }, 5ms);
        CHECK(t.stop_if([](key const&) { return true; }) == 2 && t.empty());
        auto first = t.stop_first<perhaps>();
        CHECK(!first.has_value());
    }
    CHECK(grbdim<T>::grow(60));
    grbcheckedtmrlist<key, T, ms> more;
    for (int i = 0; i < 70; ++i) {
        more.start({ 0, i }, ms{ 1 + i % 7 });
    }
    CHECK(more.stop_if([](key const& k) { return k.mark % 2 == 1; }) == 30);
    int left = 0;
    more.process_expired(100ms, [&](key const& k) { CHECK(k.mark % 2 == 0); ++left; });
    CHECK(left == 30);
}

// An iterator that refers to no container refers to an empty one of the
// thread, which lives as long as the thread - and holds the dimension. That
// of an array does not.
void iterators()
{
    using T = tg<10>;
    using A = tg<11>;
    CHECK(grbdim<T>::grow(3) && grbdim<A>::grow(3));
    std::thread([] {
        CHECK(!grbdim<T>::held_now());
        grblist<int, T>::I none;
        grblist<int, T>::I too;
        CHECK(none == too && grbdim<T>::held_now() && !grbdim<T>::grow(4));
    }).join();
    CHECK(!grbdim<T>::held_now() && grbdim<T>::grow(4));

    grbarray<int, A>::iterator       i;
    grbarray<int, A>::const_iterator ci;
    const grbarray<int, A>::iterator       i2;
    const grbarray<int, A>::const_iterator ci2;
    CHECK(i == i2 && ci == ci2 && !grbdim<A>::held_now());
    CHECK(grbdim<A>::grow(5));
    grbarray<int, A> a;
    CHECK(a.size() == 5 && (a.end() - a.begin()) == 5 && i != a.begin());
}

// Whoever has a container has it of the size the dimension is, however the
// others grow it meanwhile
void threads()
{
    using T = tg<12>;
    using d = grbdim<T>;
    std::atomic<int>         grown{ 0 };
    std::vector<std::thread> all;
    for (int t = 0; t < 4; ++t) {
        all.emplace_back([&, t] {
            std::size_t seen = 0;
            for (int i = 0; i < 3000; ++i) {
                const std::size_t want = 1 + static_cast<std::size_t>((i / 40) * 3 + t);
                const bool        did  = d::grow(want);
                grown += did ? 1 : 0;
                grbvector<std::size_t, T> v;
                const std::size_t          n = v.max_size();
                CHECK(n == d::get() && n >= seen && (!did || n >= want));
                seen = n;
                CHECK(fits(n, [&](int x) { return static_cast<bool>(v.emplace_back(static_cast<std::size_t>(x))); }) == n);
                CHECK(v.get(at<T>(n - 1)) == n - 1 && d::get() == n && d::held_now());
                grbarray<int, T> a;
                CHECK(a.size() == n);
                a.set(*grbidx<T>::be<std::optional>(n - 1), 1);
                if (i % 16 == 0) {
                    std::this_thread::yield();
                }
            }
        });
    }
    for (auto& th : all) {
        th.join();
    }
    CHECK(!d::held_now() && grown > 0 && d::grow(d::get() + 1));
}

int main()
{
    dimension();
    indices();
    holds();
    containers();
    lifetimes();
    parts();
    timers();
    iterators();
    threads();
    return 0;
}
