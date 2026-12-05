/**
 * @brief Test program for Brotli metadata storage.
 */
#include "testfont.hpp"
#include "text-complex-plus/access/brmeta.hpp"
#include "text-complex-plus/access/blockbuf.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace tca = text_complex::access;

static int test_brmeta_cycle(void* data);
static int test_brmeta_item(void* data);
static void* test_brmeta_setup(void* user_data);
static void test_brmeta_teardown(void* fixture);


static reedkiln_box const box_brmeta = {
  test_brmeta_setup,test_brmeta_teardown
};

static reedkiln_entry const tests_brmeta[] = {
  {"access/brmeta/cycle", test_brmeta_cycle },
  {"access/brmeta/item", test_brmeta_item },
  {nullptr}
};





int test_brmeta_cycle(void* data)
{
  unsigned int reserve = testfont_rand_uint_range(0,15);
  std::array<tca::brotli_meta*,2> ptr = {};
  (void)data;
  ptr[0] = tca::brmeta_new(reserve);
  ptr[1] = new tca::brotli_meta(reserve);
  std::unique_ptr<tca::brotli_meta> ptr2 =
      text_complex::access::brmeta_unique(reserve);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  text_complex::access::brmeta_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_brmeta_setup(void*) {
  return tca::brmeta_new(testfont_rand_size_range(0,16));
}

void test_brmeta_teardown(void* fixture) {
  tca::brmeta_destroy(
      static_cast<tca::brotli_meta*>(fixture)
    );
  return;
}

int test_brmeta_item(void* data)
{
  tca::brotli_meta* const table = static_cast<tca::brotli_meta*>(data);
  int i;
  unsigned char* ptr;
  if (!table)
    return Reedkiln_IGNORE;
  reedkiln_assert(table->size() == 0);
  int sz = testfont_rand_int_range(1,256);
  {
    tca::api_error res;
    table->emplace(sz, res);
    reedkiln_assert(res == tca::api_error::Success);
  }
  reedkiln_assert(table->size() == 1);
  reedkiln_assert(table->at(0).size() == sz);
  ptr = &table->at(0)[0];
  reedkiln_assert(ptr == &(*table)[0][0]);
  reedkiln_assert(ptr ==
    &static_cast<tca::brotli_meta*>(table)->at(0)[0]);
  for (int i = 0; i < sz; ++i)
    ptr[i] = (unsigned char)i;
  {
    tca::api_error res;
    table->emplace(2, res);
    reedkiln_assert(res == tca::api_error::Success);
  }
  reedkiln_assert(table->at(0).size() == sz);
  reedkiln_assert(ptr == &table->at(0)[0]);
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln::cxx_main(tests_brmeta, argc, argv, nullptr);
}
