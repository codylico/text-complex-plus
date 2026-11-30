/**
 * @brief Test program for hash chain
 */
#include "testfont.hpp"
#include "text-complex-plus/access/hashchain.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

static int test_hashchain_cycle(void* data);
static int test_hashchain_add(void* data);
static int test_hashchain_addring(void* data);
static int test_hashchain_find(void* data);
static void* test_hashchain_setupsmall(void* user_data);
static void* test_hashchain_setup(void* user_data);
static void test_hashchain_teardown(void* fixture);


static reedkiln_box const box_hashchain = {
  test_hashchain_setup,test_hashchain_teardown
};
static reedkiln_box const box_hashchain_small = {
  test_hashchain_setupsmall,test_hashchain_teardown
};

static reedkiln_entry const tests_hashchain[] = {
  {"access/hashchain/cycle", test_hashchain_cycle },
  {"access/hashchain/add", test_hashchain_add, 0, &box_hashchain },
  {"access/hashchain/add/ring", test_hashchain_addring, 0,&box_hashchain_small },
  {"access/hashchain/find", test_hashchain_find, 0,&box_hashchain_small },
  {nullptr}
};





int test_hashchain_cycle(void* data)
{
  unsigned const num = testfont_rand_uint_range(128,16777216);
  size_t const len = testfont_rand_size_range(1, 128);
  std::array<text_complex::access::hash_chain*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::hashchain_new(num, len);
  ptr[1] = new text_complex::access::hash_chain(num, len);
  std::unique_ptr<text_complex::access::hash_chain> ptr2 =
      text_complex::access::hashchain_unique(num, len);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0]->extent() == num);
  reedkiln_assert(ptr[1]->extent() == num);
  reedkiln_assert(ptr2->extent() == num);
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  reedkiln_assert(ptr[1] != ptr2.get());
  text_complex::access::hashchain_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_hashchain_setup(void* user_data) {
  unsigned const num = testfont_rand_uint_range(128,16777216);
  size_t const len = testfont_rand_size_range(1, 128);
  return text_complex::access::hashchain_new(num, len);
}

void* test_hashchain_setupsmall(void* user_data)
{
  unsigned const num = testfont_rand_uint_range(128, 512);
  size_t const len = testfont_rand_size_range(1,16);
  return text_complex::access::hashchain_new(num, len);
}

void test_hashchain_teardown(void* fixture) {
  text_complex::access::hashchain_destroy(
      static_cast<struct text_complex::access::hash_chain*>(fixture)
    );
  return;
}


int test_hashchain_add(void* data)
{
  text_complex::access::hash_chain* const p =
    static_cast<text_complex::access::hash_chain*>(data);
  int const add_count = testfont_rand_int_range(1,64);
  std::array<unsigned char,64> buf = {};
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* fill the buffer */{
    reedkiln_memrand(buf.data(), add_count);
  }
  /* add the items */{
    for (int i = 0; i < add_count; ++i) {
#if !(defined TextComplexAccessP_NO_EXCEPT)
      p->push_front(buf[i]);
#else
      text_complex::access::api_error ae;
      p->push_front(buf[i], ae);
      reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  /* check the size */{
    reedkiln_assert(p->size() == add_count);
  }
  /* check the stored bytes */{
    for (int j = 0; j < add_count; ++j) {
      int const i = add_count-j-1;
#if !(defined TextComplexAccessP_NO_EXCEPT)
      reedkiln_assert(p->at(i) == buf[j]);
#else
      reedkiln_assert((*p)[i] == buf[j]);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  return Reedkiln_OK;
}

int test_hashchain_addring(void* data)
{
  text_complex::access::hash_chain* const p =
    static_cast<text_complex::access::hash_chain*>(data);
  int const add_count = testfont_rand_int_range(1,64);
  unsigned const extent = p->extent();
  unsigned const skip_count = extent - testfont_rand_int_range(1,64);
  std::array<unsigned char,64> buf = {};
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* fill the buffer */{
    reedkiln_memrand(buf.data(), add_count);
  }
  /* skip some items */{
    for (unsigned i = 0; i < skip_count; ++i) {
      text_complex::access::api_error ae;
      p->push_front(i&255u, ae);
    }
  }
  /* add the items */{
    for (int i = 0; i < add_count; ++i) {
#if !(defined TextComplexAccessP_NO_EXCEPT)
      p->push_front(buf[i]);
#else
      text_complex::access::api_error ae;
      p->push_front(buf[i], ae);
      reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  /* check the size */{
    uint32_t const expect_size =
        (static_cast<unsigned int>(add_count+skip_count) > extent)
      ? extent : add_count+skip_count;
    reedkiln_assert(p->size() == expect_size);
  }
  /* check the stored bytes */{
    for (unsigned j = 0; j < add_count; ++j) {
      unsigned const i = add_count-j-1;
#if !(defined TextComplexAccessP_NO_EXCEPT)
      reedkiln_assert(p->at(i) == buf[j]);
#else
      reedkiln_assert((*p)[i] == buf[j]);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  return Reedkiln_OK;
}

int test_hashchain_find(void* data)
{
  text_complex::access::hash_chain* const p =
    static_cast<text_complex::access::hash_chain*>(data);
  unsigned const add_count = testfont_rand_uint_range(3,64);
  unsigned int seed = testfont_rand_uint_range(1,255);
  unsigned const extent = p->extent();
  unsigned const skip_count = extent - testfont_rand_uint_range(1,64);
  std::array<unsigned char,64> buf = {};
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* fill the buffer */{
    for (int i = 0; i < add_count; ++i) {
      buf[i] = static_cast<unsigned char>(seed++);
    }
  }
  /* skip some items */{
    for (unsigned i = 0; i < skip_count; ++i) {
      text_complex::access::api_error ae;
      p->push_front(0u, ae);
    }
  }
  /* add the items */{
    for (unsigned i = 0; i < add_count; ++i) {
#if !(defined TextComplexAccessP_NO_EXCEPT)
      p->push_front(buf[i]);
#else
      text_complex::access::api_error ae;
      p->push_front(buf[i], ae);
      reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  /* search for the stored bytes */{
    for (unsigned j = 0; j < add_count-2; ++j) {
      unsigned const i = add_count-j-1;
      unsigned const k = p->find(&buf[j]);
      if (k == static_cast<unsigned>(-1) && j < add_count-3)
        continue;
      reedkiln_assert(k == i);
    }
  }
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln_main(tests_hashchain, argc, argv, nullptr);
}
