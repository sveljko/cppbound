#if !defined(INC_GRBTESTHELP)
#define INC_GRBTESTHELP

// The `grb` containers are the very same code as the `atb` ones, on a bound
// that can grow. So they have to pass the same tests: include this, and then
// the test of the `atb` containers, which is then compiled with each `atb`
// name standing for its `grb` namesake.

#include "atbarray.hpp"
#include "atbbinheap.hpp"
#include "atbbitset.hpp"
#include "atbbound.hpp"
#include "atbdim.hpp"
#include "atbflatmap.hpp"
#include "atbflatset.hpp"
#include "atbfunction.hpp"
#include "atbfwdlist.hpp"
#include "atbhash.hpp"
#include "atblist.hpp"
#include "atblru.hpp"
#include "atbmap.hpp"
#include "atbmatrix.hpp"
#include "atbpool.hpp"
#include "atbring.hpp"
#include "atbskiplist.hpp"
#include "atbspsc.hpp"
#include "atbstring.hpp"
#include "atbtmrleanmill.hpp"
#include "atbtmrleanring.hpp"
#include "atbtmrlist.hpp"
#include "atbtmrmill.hpp"
#include "atbtmrwheel.hpp"
#include "atbtree.hpp"
#include "atbtreemap.hpp"
#include "atbvector.hpp"

#include "grbarray.hpp"
#include "grbbinheap.hpp"
#include "grbbitset.hpp"
#include "grbbound.hpp"
#include "grbflatmap.hpp"
#include "grbflatset.hpp"
#include "grbfunction.hpp"
#include "grbfwdlist.hpp"
#include "grbhash.hpp"
#include "grblist.hpp"
#include "grblru.hpp"
#include "grbmap.hpp"
#include "grbmatrix.hpp"
#include "grbpool.hpp"
#include "grbring.hpp"
#include "grbskiplist.hpp"
#include "grbspsc.hpp"
#include "grbstring.hpp"
#include "grbtmrleanmill.hpp"
#include "grbtmrleanring.hpp"
#include "grbtmrlist.hpp"
#include "grbtmrmill.hpp"
#include "grbtmrwheel.hpp"
#include "grbtree.hpp"
#include "grbtreemap.hpp"
#include "grbvector.hpp"
#include "grbdim.hpp"

// What `atbdim` is in those tests: `set()` there is what `grow()` is here
template <class Tag> struct grbdim_as_atbdim {
    static bool        set(std::size_t x) noexcept { return grbdim<Tag>::grow(x); }
    static std::size_t get() noexcept { return grbdim<Tag>::get(); }
};

#define atbdim grbdim_as_atbdim
#define atbarray grbarray
#define atbbinheap grbbinheap
#define atbbitset grbbitset
#define atbbound grbbound
#define atbcheckedfwdlist grbcheckedfwdlist
#define atbcheckedhive grbcheckedhive
#define atbcheckedhivefwdlist grbcheckedhivefwdlist
#define atbcheckedhivelist grbcheckedhivelist
#define atbcheckedhivemap grbcheckedhivemap
#define atbcheckedhiveskiplist grbcheckedhiveskiplist
#define atbcheckedhivetmrlist grbcheckedhivetmrlist
#define atbcheckedhivetmrmill grbcheckedhivetmrmill
#define atbcheckedhivetmrwheel grbcheckedhivetmrwheel
#define atbcheckedhivetree grbcheckedhivetree
#define atbcheckedhivetreemap grbcheckedhivetreemap
#define atbcheckedlist grbcheckedlist
#define atbcheckedmap grbcheckedmap
#define atbcheckedpool grbcheckedpool
#define atbcheckedskiplist grbcheckedskiplist
#define atbcheckedtmrleanmill grbcheckedtmrleanmill
#define atbcheckedtmrlist grbcheckedtmrlist
#define atbcheckedtmrmill grbcheckedtmrmill
#define atbcheckedtmrwheel grbcheckedtmrwheel
#define atbcheckedtree grbcheckedtree
#define atbcheckedtreemap grbcheckedtreemap
#define atbflatmap grbflatmap
#define atbflatset grbflatset
#define atbfunction grbfunction
#define atbfwdlist grbfwdlist
#define atbhash grbhash
#define atbhive grbhive
#define atbhivefwdlist grbhivefwdlist
#define atbhivelist grbhivelist
#define atbhivelru grbhivelru
#define atbhivemap grbhivemap
#define atbhiveskiplist grbhiveskiplist
#define atbhivetmrlist grbhivetmrlist
#define atbhivetmrmill grbhivetmrmill
#define atbhivetmrwheel grbhivetmrwheel
#define atbhivetree grbhivetree
#define atbhivetreemap grbhivetreemap
#define atbidx grbidx
#define atblist grblist
#define atblru grblru
#define atbmap grbmap
#define atbmatrix grbmatrix
#define atbmovefunction grbmovefunction
#define atbpool grbpool
#define atbring grbring
#define atbskiplist grbskiplist
#define atbspsc grbspsc
#define atbstring grbstring
#define atbtmrleanmill grbtmrleanmill
#define atbtmrleanring grbtmrleanring
#define atbtmrlist grbtmrlist
#define atbtmrmill grbtmrmill
#define atbtmrwheel grbtmrwheel
#define atbtree grbtree
#define atbtreemap grbtreemap
#define atbvector grbvector

#endif // !defined(INC_GRBTESTHELP)
