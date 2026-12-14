//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_compress.hpp>    // bit_compress
#include <xstd/ints/bit/bit_expand.hpp>      // bit_expand
#include <xstd/ints/bit/bit_reverse.hpp>     // bit_reverse
#include <xstd/ints/bit/bit_select_one.hpp>  // bit_select_one
#include <xstd/ints/bit/bit_select_zero.hpp> // bit_select_zero
#include <xstd/ints/cstdint.hpp>             // uint128
#include <cstdint>                           // uint64_t

// Each function is compiled once per target configuration, and its assembly read against the directives above it.
extern "C" {

// CHECK-LABEL: codegen_bit_compress:
// PORTABLE-NOT: {{^[[:space:]]+(pext|pdep)[[:space:]]}}
// FAST-BMI2-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// FAST-BMI2: {{^[[:space:]]+pext[[:space:]]}}
// FAST-BMI2-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
[[nodiscard]] auto codegen_bit_compress(std::uint64_t src, std::uint64_t mask)
        -> std::uint64_t
{
        return xstd::bit_compress(src, mask);
}

// CHECK-LABEL: codegen_bit_expand:
// PORTABLE-NOT: {{^[[:space:]]+(pext|pdep)[[:space:]]}}
// FAST-BMI2-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// FAST-BMI2: {{^[[:space:]]+pdep[[:space:]]}}
// FAST-BMI2-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
[[nodiscard]] auto codegen_bit_expand(std::uint64_t src, std::uint64_t mask)
        -> std::uint64_t
{
        return xstd::bit_expand(src, mask);
}

// TZCNT is BMI1's, so BMI2 alone leaves a zero test after the PDEP.
// CHECK-LABEL: codegen_bit_select_one:
// PORTABLE-NOT: {{^[[:space:]]+(pext|pdep)[[:space:]]}}
// PDEP-SELECT: {{^[[:space:]]+pdep[[:space:]]}}
// TZCNT-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// TZCNT: {{^[[:space:]]+pdep[[:space:]]}}
// TZCNT-NEXT: {{^[[:space:]]+tzcnt[[:space:]]}}
// TZCNT-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// TZCNT: {{^[[:space:]]+ret}}
[[nodiscard]] auto codegen_bit_select_one(std::uint64_t x, int k)
        -> int
{
        return xstd::bit_select_one(x, k);
}

// The zero form is the same deposit through the complement.
// CHECK-LABEL: codegen_bit_select_zero:
// PORTABLE-NOT: {{^[[:space:]]+(pext|pdep)[[:space:]]}}
// PDEP-SELECT: {{^[[:space:]]+pdep[[:space:]]}}
// TZCNT-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// TZCNT: {{^[[:space:]]+pdep[[:space:]]}}
// TZCNT-NEXT: {{^[[:space:]]+tzcnt[[:space:]]}}
// TZCNT-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// TZCNT: {{^[[:space:]]+ret}}
[[nodiscard]] auto codegen_bit_select_zero(std::uint64_t x, int k)
        -> int
{
        return xstd::bit_select_zero(x, k);
}

// CHECK-LABEL: codegen_bit_reverse:
// GFNI-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// GFNI: {{^[[:space:]]+v?gf2p8affineqb[[:space:]]}}
// GFNI: {{^[[:space:]]+bswap[[:space:]]}}
// GFNI-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// A64-NOT: {{^[[:space:]]+(b|bl|br|b\.[a-z]+|cbn?z|tbn?z)[[:space:]]}}
// A64: {{^[[:space:]]+rbit[[:space:]]}}
// A64-NOT: {{^[[:space:]]+(b|bl|br|b\.[a-z]+|cbn?z|tbn?z)[[:space:]]}}
[[nodiscard]] auto codegen_bit_reverse(std::uint64_t x)
        -> std::uint64_t
{
        return xstd::bit_reverse(x);
}

// Two blocks, each mirrored once and moved to the other's offset, with nothing left of the loop over them.
// CHECK-LABEL: codegen_bit_reverse_128:
// X86-STRAIGHT-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// GFNI: {{^[[:space:]]+v?gf2p8affineqb[[:space:]]}}
// GFNI: {{^[[:space:]]+v?gf2p8affineqb[[:space:]]}}
// X86-STRAIGHT-NOT: {{^[[:space:]]+(j[a-z]+|call)[[:space:]]}}
// A64-NOT: {{^[[:space:]]+(b|bl|br|b\.[a-z]+|cbn?z|tbn?z)[[:space:]]}}
// A64: {{^[[:space:]]+rbit[[:space:]]}}
// A64: {{^[[:space:]]+rbit[[:space:]]}}
// A64-NOT: {{^[[:space:]]+(b|bl|br|b\.[a-z]+|cbn?z|tbn?z)[[:space:]]}}
[[nodiscard]] auto codegen_bit_reverse_128(xstd::uint128 x)
        -> xstd::uint128
{
        return xstd::bit_reverse(x);
}

} // extern "C"
