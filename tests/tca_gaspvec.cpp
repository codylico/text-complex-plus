/**
 * @brief Test program for prefix list
 */
#include "testfont.hpp"
#include "text-complex-plus/access/gaspvec.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <limits>
#include <cstdio>
#include <cstdlib>
#include <cstring>


static int test_gaspvec_cycle(void* data);
static int test_gaspvec_item(void* data);
static int test_gaspvec_skip(void* data);
static void* test_gaspvec_setup(void* user_data);
static void test_gaspvec_teardown(void* fixture);

namespace tca = text_complex::access;


static reedkiln_box const box_gaspvec = {
  test_gaspvec_setup,test_gaspvec_teardown
};

static reedkiln_entry const tests_gaspvec[] = {
  {"access/gaspvec/cycle", test_gaspvec_cycle },
  {"access/gaspvec/item", test_gaspvec_item, 0,&box_gaspvec },
  {"access/gaspvec/skip", test_gaspvec_skip, 0,&box_gaspvec },
  {nullptr}
};





int test_gaspvec_cycle(void* data)
{
  std::array<tca::gasp_vector*,2> ptr = {};
  (void)data;
  ptr[0] = tca::gaspvec_new(128);
  ptr[1] = new tca::gasp_vector(128);
  std::unique_ptr<tca::gasp_vector> ptr2 = tca::gaspvec_unique(128);
  reedkiln_assert(ptr[0] != nullptr);
  reedkiln_assert(ptr[1] != nullptr);
  reedkiln_assert(ptr2.get() != nullptr);
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  tca::gaspvec_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_gaspvec_setup(void*) {
  return tca::gaspvec_new(testfont_rand_size_range(4,256));
}

void test_gaspvec_teardown(void* fixture) {
  tca::gaspvec_destroy(
      static_cast<tca::gasp_vector*>(fixture)
    );
  return;
}

int test_gaspvec_item(void* data)
{
  tca::gasp_vector* const p =
    static_cast<tca::gasp_vector*>(data);
  tca::gasp_vector const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  tca::prefix_list const* dsp[4];
  std::size_t sz = p->size();
  reedkiln_assert(sz >= 4);
  reedkiln_assert(sz <= 256);
  std::size_t i = testfont_rand_size_range(0,static_cast<int>(sz)-1);
  dsp[0] = &(*p)[i].tree;
  dsp[1] = &(*p_c)[i].tree;
  dsp[2] = &p->at(i).tree;
  dsp[3] = &p_c->at(i).tree;
  reedkiln_assert(dsp[0] != nullptr);
  reedkiln_assert(dsp[0] == dsp[1]);
  reedkiln_assert(dsp[0] == dsp[2]);
  reedkiln_assert(dsp[0] == dsp[3]);
  return Reedkiln_OK;
}

int test_gaspvec_skip(void* data)
{
  tca::gasp_vector* const p =
    static_cast<tca::gasp_vector*>(data);
  tca::gasp_vector const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  std::size_t sz = p->size();
  reedkiln_assert(sz >= 4);
  reedkiln_assert(sz <= 256);
  std::size_t i = testfont_rand_size_range(0,static_cast<int>(sz)-1);
  unsigned short x = static_cast<unsigned short>(
      testfont_rand_uint_range(0,65534));
  reedkiln_assert(p->at(i).noskip == std::numeric_limits<unsigned short>::max());
  (*p)[i].noskip = x;
  reedkiln_assert((*p_c)[i].noskip == x);
  return Reedkiln_OK;
}



int main(int argc, char **argv) {
  return reedkiln_main(tests_gaspvec, argc, argv, nullptr);
}
