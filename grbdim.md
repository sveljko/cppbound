# Allocation time bound containers that grow: `grb`

```cpp
#include "grbdim.hpp"

grbdim<Tag>
grbidx<Tag>
grbhold<Tag>
```

The `atb` containers (see [atbdim.md](atbdim.md)) have a capacity that
is set once, when the program starts. Sometimes the program does its
work in _jobs_, one after another, and how much room a job needs is
known only when it starts: a plan is loaded, a file is opened, a
session begins. Within a job nothing may be allocated; between jobs,
everything of the previous one is gone.

The `grb` containers are for that. Their dimension can _grow_ - but
only while no container of the tag is alive - and it never gets
smaller. `grb` stands for "growing bound".

They are the same code as the `cob` and the `atb` containers, with the
same interface and the same safety: an index is known, by its type, to
be within every container of its tag, and access by it takes no check.
There is no Standard counterpart of any of this.

```cpp
struct timers {};                       // a tag

void job(plan const& p)
{
    grbdim<timers>::grow(p.timers_needed());   // true, unless a container is still alive
    grbtmrlist<id, timers, ms> list;           // room for that many - or more, if an earlier job needed more
    ...                                         // nothing is allocated here
}                                               // the list is gone: the dimension can grow again
```


# The dimension

```cpp
static bool        grbdim<Tag>::grow(std::size_t x) noexcept;
static std::size_t grbdim<Tag>::get() noexcept;
static bool        grbdim<Tag>::held_now() noexcept;
```

The dimension of a tag is 0 until it is grown.

`grow(x)` makes the dimension at least `x`, and returns whether it is
that now:

* if it is `x` or more already, nothing is done and `true` is returned,
  whatever is alive;
* if it is less, and nothing holds it, it becomes `x`: `true`;
* if it is less, and something holds it, nothing changes: `false`.

So `grow()` never makes the dimension smaller, and a job that needs
less than an earlier one gets what that one had.

`get()` returns the dimension. Unlike `atbdim<Tag>::get()`, looking at
it changes nothing.

`held_now()` tells whether something holds the dimension: when
`grow()` returns `false`, this is why. It is for finding what was left
alive; by the time you look at the answer, another thread may have
changed it.

All three may be called from any thread at any time. A thread that
makes a container while another grows the dimension gets a container
of the dimension as it was before, or as it is after - never of
something in between, and the dimension does not change while that
container lives.


# What holds the dimension

Every `grb` container, from when it is made until it is destroyed.
A copy is a container, and so is what a container is "moved" to (as
for `atb`, a move copies). Assigning to a container that exists makes
none.

Also:

* A container of a dimension worked out from another, with `atbpart`
  (see [atbdim.md](atbdim.md)), holds the dimension it is worked out
  from. That is how a timer wheel, whose spokes are of a part of the
  dimension, holds the whole of it. Such a dimension can not be grown
  itself: `grbdim<atbpart<...>>::grow(x)` only tells whether it is `x`
  or more.
* A matrix holds the dimensions of both of its tags.
* **An iterator that refers to no container.** A default constructed
  iterator of a list, a forward list, a skiplist, a map, a tree, a
  vector or a matrix refers to an empty container of its thread, which
  is made then and lives until the thread ends. That container holds
  the dimension like any other, so from then on, and for as long as
  that thread runs, the dimension can not grow. (For the `atb`
  containers the same thing makes the dimension final.) The iterators
  of an `grbarray` are the exception: they hold nothing.

  So, where the dimension is to grow again, do not default construct
  such iterators - or do it in a thread that ends with the job.

```cpp
template <class Tag> class grbhold;
```

An `grbhold<Tag>` holds the dimension for as long as it lives. It is
what the containers have inside. Have one of your own around what you
sized by `grbdim<Tag>::get()` yourself and want to stay in step with
the containers:

```cpp
grbhold<points> keep;                              // from here on it can't grow
std::vector<double> weights(grbdim<points>::get());
```

A copy of a hold is another hold. `grbhold<Tag>::idle()` is one that
holds nothing, and `holds()` tells which it is.


# An index of a tag

```cpp
template <class Tag> class grbidx;
```

As [`atbidx`](atbdim.md) is for `atb`: a number known to be less than
the dimension, got only from functions that check (`be<V>(x)`,
`first<V>()`, `last<V>()`, `range()`), moved with `advance()` and
`ebb()`, read with `get()`, compared with all six comparisons.

An index stays good when the dimension grows: it is less than the
dimension was when it was made, so it is less than the dimension is
now, and every container that is alive has as many elements as the
dimension is now. An index of 3, made when the dimension was 4, is an
element of an array made later, when it was 9.

`last<V>()` and `range()` are of the dimension as it is when they are
called: after it has grown, there are more indices.

An `grbidx<Tag>` and an `atbidx<Tag>` are different types, also for
the same tag: the two kinds of dimension have nothing to do with each
other.


# The `grb` containers

Each `atb` container has an `grb` namesake, in a header of the same
name with `grb` for `atb`, with the same template arguments:
`grbarray<T, Tag>`, `grbvector<T, Tag>`, `grblist<T, Tag>`,
`grbfwdlist<T, Tag>`, `grbskiplist<T, Tag>`, `grbmap<K, V, Tag>`,
`grbtree<T, Tag>`, `grbtreemap<K, V, Tag>`, `grbflatset<T, Tag>`,
`grbflatmap<K, V, Tag>`, `grbpool<T, Tag>`, `grbhive<T, Tag>`,
`grbring<T, Tag>`, `grbspsc<T, Tag>`, `grbbitset<Tag>`,
`grbhash<K, V, Tag>`, `grblru<K, V, Tag>`, `grbbinheap<T, Tag>`,
`grbstring<Tag>`, `grbmatrix<T, RowTag, ColumnTag>`,
`grbfunction<S, Tag>`, `grbmovefunction<S, Tag>`, and the timers:
`grbtmrlist<ID, Tag, U>`, `grbtmrwheel<ID, Tag, U, SPOKES>`,
`grbtmrmill<ID, Tag, U, LVL, DIM, EXACT>`,
`grbtmrleanmill<ID, Tag, U, NULIFY, LVL, DIM>` and
`grbtmrleanring<ID, Tag, U, NULIFY>`. The `checked` and `hive` names
go the same way: `grbcheckedlist`, `grbhivetmrwheel` and so on.

Everything that [atbdim.md](atbdim.md) says of an `atb` container
goes for its `grb` namesake - storage on the heap, allocated when the
container is made and never after; deep copies and no moves; nothing
`constexpr`; an `grbidx<Tag>` where the `cob` one takes a `cobint` -
except for what this document is about:

* the capacity is the dimension **as it is when the container is
  made**, so containers of the same tag made at different times can be
  of different sizes - but never two that are alive at the same time;
* making a container does not make the dimension final: it holds it
  while the container lives.

Links and handles (of lists, pools, maps) and the indices of timers
belong to the container they were got from, as always. One that
outlives its container is of no use, but is harmless: with a container
made later it is, at worst, the link of some other element.


# What makes it sound

Each block of storage of a container comes with a hold on the
dimension, taken before the dimension is looked at to allocate it. The
dimension changes only while there are no holds. So for as long as a
container lives, the dimension is what its storage was allocated by:
one slot more than the dimension, as for `atb`, with what indexes it
being at most the dimension.

An index, a slot or a link can only be made by a check against the
dimension as it is then, and the dimension only grows. So whatever
exists is at most the dimension as it is now - which is the size of
every container that is alive.

Taking a hold and growing exclude each other with two atomic numbers
and no lock: growing waits for nothing (it fails if there is a hold),
and taking a hold waits only for the few instructions that a growing
in progress takes.

The cost: nothing when a container is used. Making and destroying a
container changes an atomic counter once for each block of its
storage.
