/**
 * @brief Test program for zcvt state
 */
#include "testfont.hpp"
#include "text-complex-plus/access/zcvt.hpp"
#include "text-complex-plus/access/zutil.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace tca = text_complex::access;

static int test_zcvt_cycle(void* data);
static int test_zcvt_in_none(void* data);
static void* test_zcvt_setup(void* user_data);
static void test_zcvt_teardown(void* fixture);


static reedkiln_box const box_zcvt = {
  test_zcvt_setup,test_zcvt_teardown
};

static reedkiln_entry const tests_zcvt[] = {
  {"access/zcvt/cycle", test_zcvt_cycle },
  {"access/zcvt/in/none", test_zcvt_in_none, 0,&box_zcvt },
  {nullptr}
};





int test_zcvt_cycle(void* data)
{
  std::array<tca::zcvt_state*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::zcvt_new(64,128,16);
  ptr[1] = new text_complex::access::zcvt_state(64,128,16);
  std::unique_ptr<text_complex::access::zcvt_state> ptr2 =
      text_complex::access::zcvt_unique(64,128,16);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  reedkiln_assert(ptr[1] != ptr2.get());
  text_complex::access::zcvt_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_zcvt_setup(void* user_data) {
  return text_complex::access::zcvt_new(64,128,16);
}

void test_zcvt_teardown(void* fixture) {
  text_complex::access::zcvt_destroy(
      static_cast<struct text_complex::access::zcvt_state*>(fixture)
    );
  return;
}


int test_zcvt_in_none(void* data)
{
  text_complex::access::zcvt_state* const p =
    static_cast<text_complex::access::zcvt_state*>(data);
  constexpr unsigned BufSize = 128+11;
  std::array<unsigned char,BufSize> buf = {{8u,29u,1u}};
  std::size_t const len = testfont_rand_size_range(0,128);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* "compress" some data */{
    unsigned checksum;
    unsigned char *const check_buffer = buf.data()+7+len;
    reedkiln_memrand(&buf[7], len);
    checksum = text_complex::access::zutil_adler32(len, buf.data()+7);
    buf[3] = (len)&0xff;
    buf[4] = (len>>8)&0xff;
    buf[5] = (~len)&0xff;
    buf[6] = ((~len)>>8)&0xff;
    check_buffer[0] = (checksum>>24)&0xff;
    check_buffer[1] = (checksum>>16)&0xff;
    check_buffer[2] = (checksum>> 8)&0xff;
    check_buffer[3] = (checksum    )&0xff;
  }
  /* extract some data */{
    std::size_t const total = len+11;
    std::array<unsigned char,128> to_buf = {};
    unsigned char const* from_next;
    unsigned char* to_next;
    text_complex::access::api_error ae =
      text_complex::access::zcvt_in(*p, buf.data(), buf.data()+total, from_next,
          to_buf.data(), to_buf.data()+128, to_next);
    reedkiln_assert(ae == tca::api_error::Success);
    reedkiln_assert(to_next-to_buf.data() == len);
    reedkiln_assert(from_next-buf.data() == total);
    reedkiln_assert(std::memcmp(to_buf.data(), &buf[7], len) == 0);
  }
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln_main(tests_zcvt, argc, argv, nullptr);
}
