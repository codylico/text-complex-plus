
#include "testfont.hpp"
#include "text-complex-plus/access/offtable.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


static int test_offtable_cycle(void* data);
static int test_offtable_item(void* data);
static void* test_offtable_setup(void* user_data);
static void test_offtable_teardown(void* fixture);



static reedkiln_box const box_offtable = {
  test_offtable_setup, test_offtable_teardown
};

static reedkiln_entry const tests_offtable[] = {
  {"access/offtable/cycle", test_offtable_cycle },
  {"access/offtable/item", test_offtable_item, 0,&box_offtable },
  {nullptr}
};





int test_offtable_cycle(void* data)
{
  std::array<text_complex::access::offset_table*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::offtable_new(12);
  ptr[1] = new text_complex::access::offset_table(12);
  std::unique_ptr<text_complex::access::offset_table> ptr2 =
      text_complex::access::offtable_unique(12);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  text_complex::access::offtable_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_offtable_setup(void* user_data) {
  return text_complex::access::offtable_new(testfont_rand_size_range(4,256));
}

void test_offtable_teardown(void* fixture) {
  text_complex::access::offtable_destroy(
      static_cast<text_complex::access::offset_table*>(fixture)
    );
  return;
}

int test_offtable_item(void* data)
{
  text_complex::access::offset_table* const offtable =
    (text_complex::access::offset_table*)data;
  text_complex::access::offset_table const* const offtable_c = offtable;
  if (offtable == nullptr)
    return Reedkiln_IGNORE;
  (void)data;
  std::array<struct text_complex::access::offset_line const*,4> dsp = {};
  std::size_t sz = offtable->size();
  reedkiln_assert(sz >= 4);
  reedkiln_assert(sz <= 256);
  std::size_t i = testfont_rand_size_range(0,static_cast<int>(sz)-1);
  dsp[0] = &(*offtable)[i];
  dsp[1] = &(*offtable_c)[i];
  dsp[2] = &offtable->at(i);
  dsp[3] = &offtable_c->at(i);
  reedkiln_assert(dsp[0]);
  reedkiln_assert(dsp[0] == dsp[1]);
  reedkiln_assert(dsp[0] == dsp[2]);
  reedkiln_assert(dsp[0] == dsp[3]);
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln_main(tests_offtable, argc, argv, nullptr);
}
