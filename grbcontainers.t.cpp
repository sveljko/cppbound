// The test of the `atb` containers, for the `grb` ones (see grbtesthelp.hpp).
// Its `main` says that a dimension can be set only once, which is not so
// here, so there is another.
#include "grbtesthelp.hpp"

#define main atb_main
#include "atbcontainers.t.cpp"
#undef main

int main(int argc, char**)
{
    CHECK(grbdim<dim>::grow(DIM + static_cast<std::size_t>(argc) - 1));
    CHECK(grbdim<rows>::grow(4) && grbdim<cols>::grow(3) && grbdim<big>::grow(300) && grbdim<one>::grow(1));

    pool();
    lists();
    skiplists();
    vectors();
    strings();
    rings_bits_hashes();
    matrices();
    nothing();
    lifetimes();

    // It does not get smaller, and that of `unset` was never grown
    CHECK(grbdim<dim>::grow(5) && (grbdim<dim>::get() == DIM) && (grbdim<unset>::get() == 0));
    return 0;
}
