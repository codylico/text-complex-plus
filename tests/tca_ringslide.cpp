/**
 * @brief Test program for slide ring
 */
#include "testfont.hpp"
#include "text-complex-plus/access/ringslide.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

static int test_ringslide_cycle(void* data);
static int test_ringslide_maxsize(void* data);
static int test_ringslide_add(void* data);
static int test_ringslide_addring(void* data);
static void* test_ringslide_setupsmall(void* user_data);
static void* test_ringslide_setup(void* user_data);
static void test_ringslide_teardown(void* fixture);


static reedkiln_box const box_ringslide = {
  test_ringslide_setup,test_ringslide_teardown
};
static reedkiln_box const box_ringslide_small = {
  test_ringslide_setupsmall,test_ringslide_teardown
};

static reedkiln_entry const tests_ringslide[] = {
  {"access/ringslide/cycle", test_ringslide_cycle },
  {"access/ringslide/maxsize", test_ringslide_maxsize, 0,&box_ringslide },
  {"access/ringslide/add", test_ringslide_add, 0,&box_ringslide },
  {"access/ringslide/add/ring", test_ringslide_addring, 0,&box_ringslide_small },
  {nullptr}
};





int test_ringslide_cycle(void* data)
{
  unsigned const num = testfont_rand_uint_range(128,16777216);
  std::array<text_complex::access::slide_ring*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::ringslide_new(num);
  ptr[1] = new text_complex::access::slide_ring(num);
  std::unique_ptr<text_complex::access::slide_ring> ptr2 =
      text_complex::access::ringslide_unique(num);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0]->extent() == num);
  reedkiln_assert(ptr[1]->extent() == num);
  reedkiln_assert(ptr2->extent() == num);
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  reedkiln_assert(ptr[1] != ptr2.get());
  text_complex::access::ringslide_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_ringslide_setup(void* user_data) {
  unsigned const num = testfont_rand_uint_range(128,16777216);
  return text_complex::access::ringslide_new(num);
}

void* test_ringslide_setupsmall(void* user_data)
{
  unsigned const num = testfont_rand_uint_range(128,512);
  return text_complex::access::ringslide_new(num);
}

void test_ringslide_teardown(void* fixture) {
  text_complex::access::ringslide_destroy(
      static_cast<struct text_complex::access::slide_ring*>(fixture)
    );
  return;
}


int test_ringslide_maxsize(void* data)
{
  text_complex::access::slide_ring* const p =
    static_cast<text_complex::access::slide_ring*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  reedkiln_assert(p->max_size() >= 16777200);
  return Reedkiln_OK;
}

int test_ringslide_add(void* data)
{
  text_complex::access::slide_ring* const p =
    static_cast<text_complex::access::slide_ring*>(data);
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

int test_ringslide_addring(void* data)
{
  text_complex::access::slide_ring* const p =
    static_cast<text_complex::access::slide_ring*>(data);
  int const add_count = testfont_rand_int_range(1,64);
  unsigned const extent = p->extent();
  unsigned const skip_count = extent - testfont_rand_uint_range(1,64);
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
    unsigned const expect_size =
        (static_cast<unsigned int>(add_count+skip_count) > extent)
      ? extent : add_count+skip_count;
    reedkiln_assert(p->size() == expect_size);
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


int main(int argc, char **argv) {
  return reedkiln_main(tests_ringslide, argc, argv, nullptr);
}
