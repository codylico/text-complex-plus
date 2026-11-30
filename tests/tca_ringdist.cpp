/**
 * @brief Test program for distance ring
 */
#include "testfont.hpp"
#include "text-complex-plus/access/ringdist.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <new>
#include <limits>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

struct test_ringdist_fixture {
  bool special_tf;
  unsigned int direct_count;
  unsigned int postfix_size;
  std::unique_ptr<text_complex::access::distance_ring> rd;
};

static struct { unsigned int code; unsigned int bits; }
const test_ringdist_bit_comp_1951[30] = {
    { 0, 0}, {1, 0}, {2, 0}, {3, 0},
    { 4, 1}, {5, 1}, {6, 2}, {7, 2},
    { 8, 3}, {9, 3},{10, 4},{11, 4},
    {12, 5},{13, 5},{14, 6},{15, 6},
    {16, 7},{17, 7},{18, 8},{19, 8},
    {20, 9},{21, 9},{22,10},{23,10},
    {24,11},{25,11},{26,12},{27,12},
    {28,13},{29,13}
  };


static int test_ringdist_cycle(void* data);
static int test_ringdist_1951_bit_count(void* data);
static int test_ringdist_7932_bit_count(void* data);
static int test_ringdist_1951_decode(void* data);
static int test_ringdist_7932_decode(void* data);
static int test_ringdist_encode(void* data);
static int test_ringdist_reconfigure(void* data);
static void* test_ringdist_1951_setup(void* user_data);
static void* test_ringdist_7932_setup(void* user_data);
static void test_ringdist_teardown(void* fixture);



static reedkiln_box const box_ringdist_1951 = {
  test_ringdist_1951_setup,test_ringdist_teardown
};
static reedkiln_box const box_ringdist_7932 = {
  test_ringdist_7932_setup,test_ringdist_teardown,
};


static reedkiln_entry const tests_ringdist[] = {
  {"access/ringdist/cycle", test_ringdist_cycle },
  {"access/ringdist/1951/bit_count", test_ringdist_1951_bit_count, 0,&box_ringdist_1951 },
  {"access/ringdist/7932/bit_count", test_ringdist_7932_bit_count, 0,&box_ringdist_7932 },
  {"access/ringdist/1951/decode", test_ringdist_1951_decode, 0,&box_ringdist_1951 },
  {"access/ringdist/7932/decode", test_ringdist_7932_decode, 0,&box_ringdist_7932 },
  {"access/ringdist/1951/encode", test_ringdist_encode, 0,&box_ringdist_1951 },
  {"access/ringdist/7932/encode", test_ringdist_encode, 0,&box_ringdist_7932 },
  {"access/ringdist/7932/reconfigure", test_ringdist_reconfigure, 0,&box_ringdist_7932 },
  {nullptr}
};





int test_ringdist_cycle(void* data)
{
  std::array<text_complex::access::distance_ring*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::ringdist_new(false);
  ptr[1] = new text_complex::access::distance_ring(false);
  std::unique_ptr<text_complex::access::distance_ring> ptr2 =
      text_complex::access::ringdist_unique(false);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  text_complex::access::ringdist_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_ringdist_1951_setup(void* user_data)
{
  std::unique_ptr<test_ringdist_fixture> out;
  out.reset(new (std::nothrow) test_ringdist_fixture);
  if (out) {
    out->special_tf = false;
    out->direct_count = 4u;
    out->postfix_size = 0u;
    out->rd = text_complex::access::ringdist_unique
      (out->special_tf, out->direct_count, out->postfix_size);
    if (!out->rd)
      out.reset(nullptr);
  }
  return out.release();
}

void* test_ringdist_7932_setup(void* user_data)
{
  auto& args = *static_cast<tcmplxAtest_arg*>(user_data);
  std::unique_ptr<test_ringdist_fixture> out;
  out.reset(new (std::nothrow) test_ringdist_fixture);
  if (out) {
    out->special_tf = true;
    /* inspect params */{
      /* NDIRECT */{
        char const* p = args.ndirect.c_str();
        char* ep = nullptr;
        unsigned long int n = ~0lu;
        if (p != nullptr) {
          n = std::strtoul(p,&ep,0);
        }
        if (ep != nullptr && *ep == '\0'
        &&  n < std::numeric_limits<unsigned int>::max())
        {
          out->direct_count = (unsigned int)n;
        } else out->direct_count = testfont_rand_uint_range(0u,120u);
      }
      /* NPOSTFIX */{
        char const* p = args.npostfix.c_str();
        char* ep = nullptr;
        unsigned long int n = ~0lu;
        if (p != nullptr) {
          n = std::strtoul(p,&ep,0);
        }
        if (ep != nullptr && *ep == '\0'
        &&  n < std::numeric_limits<unsigned int>::max())
        {
          out->postfix_size = (unsigned int)n;
        } else out->postfix_size = testfont_rand_uint_range(0u,3u);
      }
    }
    out->rd = text_complex::access::ringdist_unique
      (out->special_tf, out->direct_count, out->postfix_size);
    if (!out->rd)
      out.reset(nullptr);
  }
  return out.release();
}

void test_ringdist_teardown(void* fixture) {
  struct test_ringdist_fixture *fixt =
    static_cast<struct test_ringdist_fixture*>(fixture);
  if (fixt) {
    delete fixt;
  }
  return;
}

int test_ringdist_1951_bit_count(void* data)
{
  struct test_ringdist_fixture *const fixt =
    static_cast<struct test_ringdist_fixture*>(data);
  text_complex::access::distance_ring* const p =
    (fixt) ? fixt->rd.get() : nullptr;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* inspect */{
    size_t i;
    for (i = 0u; i < 30u; ++i) {
      reedkiln_assert(
          p->bit_count(test_ringdist_bit_comp_1951[i].code)
            == test_ringdist_bit_comp_1951[i].bits
        );
    }
  }
  return Reedkiln_OK;
}

int test_ringdist_7932_bit_count(void* data)
{
  struct test_ringdist_fixture *const fixt =
    static_cast<struct test_ringdist_fixture*>(data);
  text_complex::access::distance_ring* const p =
    (fixt) ? fixt->rd.get() : nullptr;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  unsigned int alpha_size;
  /* recompute alphabet size */{
    alpha_size = 16 + fixt->direct_count + (48 << fixt->postfix_size);
  }
  /* iterate over the alphabet */{
    unsigned int dcode;
    unsigned int const ndirect = fixt->direct_count;
    unsigned int const npostfix = fixt->postfix_size;
    for (dcode = 0; dcode < alpha_size; ++dcode) {
      if (dcode < 16) {
        /* special code */
        reedkiln_assert(p->bit_count(dcode) == 0);
      } else if (dcode < 16 + ndirect) {
        /* direct code */
        reedkiln_assert(p->bit_count(dcode) == 0);
      } else {
        /* indirect code */
        unsigned int const ndistbits =
          1 + ((dcode - ndirect - 16) >> (npostfix + 1));
        reedkiln_assert(p->bit_count(dcode) == ndistbits);
      }
    }
  }
  return Reedkiln_OK;
}

int test_ringdist_1951_decode(void* data)
{
  test_ringdist_fixture *const fixt =
    static_cast<test_ringdist_fixture*>(data);
  text_complex::access::distance_ring* const p =
    (fixt) ? fixt->rd.get() : nullptr;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  unsigned int back_dist;
  unsigned int decomposed_code;
  unsigned int decomposed_extra;
  /* compose 1951 encoding of distance */{
    unsigned int back_bit_count = 0u;
    unsigned int num_bits;
    back_dist = testfont_rand_uint_range(1u,32768u);
    /* count bits in distance */{
      unsigned int bd;
      for (bd = back_dist-1u; bd > 0u; bd >>= 1u) {
        back_bit_count += 1u;
      }
    }
    /* select bit length */{
      num_bits = back_bit_count > 2u ? (back_bit_count-2u) : 0u;
    }
    /* decompose */{
      if (num_bits == 0u) {
        decomposed_code = back_dist-1u;
        decomposed_extra = 0u;
      } else {
        decomposed_code = (num_bits*2u)+2u + (
              (back_dist-1u)&(1<<(back_bit_count-2u))
            ?1u:0u);
        decomposed_extra = (back_dist-1u)&((1<<num_bits)-1u);
      }
    }
  }
  /* inspect */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    reedkiln_assert(p->decode(decomposed_code,decomposed_extra,0) == back_dist);
#else
    text_complex::access::api_error ae;
    reedkiln_assert(p->decode(decomposed_code,decomposed_extra,ae) == back_dist);
    reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  return Reedkiln_OK;
}

int test_ringdist_7932_decode(void* data)
{
  auto *const fixt = static_cast<test_ringdist_fixture*>(data);
  text_complex::access::distance_ring* const p =
    (fixt) ? fixt->rd.get() : nullptr;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  return Reedkiln_IGNORE;
}

int test_ringdist_encode(void* data)
{
  auto *const fixt = static_cast<struct test_ringdist_fixture*>(data);
  text_complex::access::distance_ring* const p =
    (fixt) ? fixt->rd.get() : nullptr;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* round-trip test */{
    int j;
    text_complex::access::distance_ring q
      (fixt->special_tf, fixt->direct_count, fixt->postfix_size);
    q = *p;
    for (j = 0; j < 100; ++j) {
      unsigned int back_dist = testfont_rand_uint_range(1u,32768u);
      text_complex::access::uint32 decomposed_extra;
      unsigned int decomposed_code;
#if !(defined TextComplexAccessP_NO_EXCEPT)
      decomposed_code = p->encode(back_dist, decomposed_extra, 0);
      reedkiln_assert(decomposed_code !=
        std::numeric_limits<unsigned int>::max());
      reedkiln_assert(q.decode(decomposed_code,decomposed_extra, 0) == back_dist);
#else
      text_complex::access::api_error ae;
      decomposed_code = p->encode(back_dist, decomposed_extra, ae);
      reedkiln_assert(ae == text_complex::access::api_error::Success);
      reedkiln_assert(decomposed_code != std::numeric_limits<unsigned int>::max());
      reedkiln_assert(q.decode(decomposed_code,decomposed_extra,ae) == back_dist);
      reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  return Reedkiln_OK;
}


int test_ringdist_reconfigure(void* data)
{
  test_ringdist_fixture *const fixt = static_cast<test_ringdist_fixture*>(data);
  text_complex::access::distance_ring* const p = (fixt ? fixt->rd.get() : nullptr);
  unsigned int back_dist = testfont_rand_uint_range(1u,32768u);
  if (p == NULL)
    return Reedkiln_IGNORE;
  text_complex::access::uint32 decomposed_extra = 0;
  unsigned int decomposed_code = p->encode(back_dist, decomposed_extra, 32768u);
  reedkiln_assert(decomposed_code != UINT_MAX);
  text_complex::access::api_error res;
  p->reconfigure(1, testfont_rand_uint_range(0,120), fixt->postfix_size, res);
  reedkiln_assert(res == tca::api_error::Success);
  decomposed_code = p->encode(back_dist, decomposed_extra, 32768u);
  reedkiln_assert(decomposed_code == 0);
  return Reedkiln_OK;
}



int main(int argc, char **argv) {
  tcmplxAtest_arg args = {};
  return testfont_do_main(tests_ringdist, &args, argc, argv);
}
