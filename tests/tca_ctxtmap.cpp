/**
 * @brief Test program for context map
 */
#include "testfont.hpp"
#include "text-complex-plus/access/ctxtmap.hpp"
#include "reedkiln/reedkiln.h"
#include <vector>
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

static int test_ctxtmap_cycle(void* data);
static int test_ctxtmap_item(void* data);
static int test_ctxtmap_distcontext(void* data);
static int test_ctxtmap_litcontext(void* data);
static int test_ctxtmap_imtf(void* data);
static int test_ctxtmap_mtf(void* data);
static int test_ctxtmap_modes(void* data);
static void* test_ctxtmap_setup(void* user_data);
static void test_ctxtmap_teardown(void* fixture);

/* NOTE from RFC7932 */
static void InverseMoveToFrontTransform
  (unsigned char* v, int v_len);


static reedkiln_box const box_ctxtmap = {
  test_ctxtmap_setup,test_ctxtmap_teardown
};

static reedkiln_entry const tests_ctxtmap[] = {
  {"access/ctxtmap/cycle", test_ctxtmap_cycle },
  {"access/ctxtmap/item", test_ctxtmap_item, 0,&box_ctxtmap },
  {"access/ctxtmap/distance_context", test_ctxtmap_distcontext },
  {"access/ctxtmap/literal_context", test_ctxtmap_litcontext },
  {"access/ctxtmap/imtf", test_ctxtmap_imtf, 0,&box_ctxtmap },
  {"access/ctxtmap/mtf", test_ctxtmap_mtf, 0,&box_ctxtmap },
  {"access/ctxtmap/modes", test_ctxtmap_modes, 0,&box_ctxtmap },
  {nullptr}
};



/* NOTE adapted from RFC7932 */
void InverseMoveToFrontTransform(unsigned char* v, int v_len) {
  std::array<unsigned char,256> mtf = {};
  for (int i = 0; i < 256; ++i) {
     mtf[i] = static_cast<unsigned char>(i);
  }
  for (int i = 0; i < v_len; ++i) {
     unsigned char index = v[i];
     unsigned char value = mtf[index];
     v[i] = value;
     for (; index; --index) {
        mtf[index] = mtf[index - 1];
     }
     mtf[0] = value;
  }
}


int test_ctxtmap_cycle(void* data)
{
  text_complex::access::context_map* ptr[2];
  (void)data;
  ptr[0] = text_complex::access::ctxtmap_new();
  ptr[1] = new text_complex::access::context_map();
  std::unique_ptr<text_complex::access::context_map> ptr2 =
      text_complex::access::ctxtmap_unique();
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  reedkiln_assert(ptr[1] != ptr2.get());
  text_complex::access::ctxtmap_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_ctxtmap_setup(void* ) {
  return text_complex::access::ctxtmap_new(
      testfont_rand_size_range(1,256), testfont_rand_int_range(0,1)?4:64
    );
}

void test_ctxtmap_teardown(void* fixture) {
  text_complex::access::ctxtmap_destroy(
      static_cast<text_complex::access::context_map*>(fixture)
    );
  return;
}

int test_ctxtmap_item(void* data)
{
  text_complex::access::context_map* const p =
    static_cast<text_complex::access::context_map*>(data);
  text_complex::access::context_map const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* */{
    unsigned char* data_ptr = p->data();
    std::size_t j;
    reedkiln_assert(data_ptr == p_c->data());
    for (j = 0; j < p->block_types(); ++j) {
      std::size_t i;
      for (i = 0; i < p->contexts(); ++i, ++data_ptr) {
        unsigned char const x =
          static_cast<unsigned char>(testfont_rand_int_range(0,255));
        p->at(j,i) = x;
        reedkiln_assert(data_ptr == &(*p_c)(j,i));
        reedkiln_assert(data_ptr == &(*p)(j,i));
        reedkiln_assert(data_ptr == &p_c->at(j,i));
        reedkiln_assert(data_ptr == &p->at(j,i));
        reedkiln_assert(x == p_c->at(j,i));
      }
    }
  }
  return Reedkiln_OK;
}

int test_ctxtmap_distcontext(void* data)
{
  unsigned long int len = testfont_rand_int_range(0,10);
  size_t ctxt;
  /* query the context */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    bool err_caught = false;
    try {
      ctxt = text_complex::access::ctxtmap_distance_context(len);
    } catch (text_complex::access::api_exception const& ae) {
      err_caught = true;
    }
    if (len < 2) {
      reedkiln_assert(err_caught);
    }
#else
    text_complex::access::api_error ae;
    ctxt = text_complex::access::ctxtmap_distance_context(len, ae);
    if (len < 2) {
      reedkiln_assert(ae != text_complex::access::api_error::Success);
    }
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* inspect the result */if (len >= 2) {
    switch (len) {
    case 2: reedkiln_assert(ctxt == 0); break;
    case 3: reedkiln_assert(ctxt == 1); break;
    case 4: reedkiln_assert(ctxt == 2); break;
    default: reedkiln_assert(ctxt == 3); break;
    }
  }
  return Reedkiln_OK;
}

int test_ctxtmap_litcontext(void* data)
{
  text_complex::access::context_map_mode const m =
     static_cast<text_complex::access::context_map_mode>(
        testfont_rand_int_range(0,4)
      );
  std::array<unsigned char,2> hist = {};
  size_t ctxt;
  reedkiln_memrand(hist.data(), hist.size());
  /* query the context */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    bool err_caught = false;
    try {
      ctxt = text_complex::access::ctxtmap_literal_context
          (m, hist[0], hist[1]);
    } catch (text_complex::access::api_exception const& ae) {
      err_caught = true;
    }
    if (static_cast<int>(m) >= 4) {
      reedkiln_assert(err_caught);
    }
#else
    text_complex::access::api_error ae;
    ctxt = text_complex::access::ctxtmap_literal_context
        (m, hist[0], hist[1], ae);
    if (static_cast<int>(m) >= 4) {
      reedkiln_assert(ae != text_complex::access::api_error::Success);
    }
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* inspect the result */if (static_cast<int>(m) < 4) {
    switch (m) {
    case text_complex::access::context_map_mode::LSB6:
      reedkiln_assert(ctxt == (hist[0]&0x3f));
      break;
    case text_complex::access::context_map_mode::MSB6:
      reedkiln_assert(ctxt == (hist[0]>>2));
      break;
    case text_complex::access::context_map_mode::UTF8:
    case text_complex::access::context_map_mode::Signed:
      /* ? */
      break;
    }
  }
  return Reedkiln_OK;
}

int test_ctxtmap_imtf(void* data)
{
  text_complex::access::context_map* const p =
    static_cast<text_complex::access::context_map*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* */{
    std::size_t const isize = p->contexts() * p->block_types();
    unsigned char* const data = p->data();
    std::vector<unsigned char> mem(isize);
    reedkiln_memrand(data, isize);
    std::memcpy(&mem[0], data, isize*sizeof(unsigned char));
    /* apply the inverse transform */{
      text_complex::access::ctxtmap_revert_movetofront(*p);
      InverseMoveToFrontTransform(&mem[0], isize);
    }
    reedkiln_assert(std::memcmp(data, &mem[0], isize) == 0);
  }
  return Reedkiln_OK;
}
int test_ctxtmap_mtf(void* data)
{
  text_complex::access::context_map* const p =
    static_cast<text_complex::access::context_map*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* */{
    std::size_t const isize = p->contexts() * p->block_types();
    unsigned char* const data = p->data();
    std::vector<unsigned char> mem(isize);
    reedkiln_memrand(data, isize);
    std::memcpy(&mem[0], data, isize*sizeof(unsigned char));
    /* apply the inverse transform */{
      text_complex::access::ctxtmap_apply_movetofront(*p);
      InverseMoveToFrontTransform(data, isize);
    }
    reedkiln_assert(std::memcmp(data, &mem[0], isize) == 0);
  }
  return Reedkiln_OK;
}

int test_ctxtmap_modes(void* data)
{
  auto* const p = static_cast<tca::context_map*>(data);
  if (!p)
    return Reedkiln_IGNORE;
  /* */{
    size_t blocks = p->block_types();
    auto mode = static_cast<tca::context_map_mode>(testfont_rand_int_range(0,3));
    size_t choice = testfont_rand_size_range(0,blocks-1);
    p->set_mode(choice, mode);
    reedkiln_assert(p->get_mode(choice) == mode);
  }
  return Reedkiln_OK;
}





int main(int argc, char **argv) {
  return reedkiln::cxx_main(tests_ctxtmap, argc, argv, nullptr);
}
