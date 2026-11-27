/**
 * @brief Test program for Brotli conversion API.
 */
#include "testfont.hpp"
#include "text-complex-plus/access/brcvt.hpp"
#include "text-complex-plus/access/brmeta.hpp"
#include "text-complex-plus/access/blockbuf.hpp"
#include "text-complex-plus/access/zutil.hpp"
#include "reedkiln/reedkiln.h"
#include <memory>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace tca = text_complex::access;

static int test_brcvt_cycle(void* data);
static int test_brcvt_metadata_ptr(void* data);
static int test_brcvt_metadata_cycle(void* data);
static int test_brcvt_zsrtostr_none(void* data);
static int test_brcvt_flush(void* data);
static void* test_brcvt_setup(void* user_data);
static void test_brcvt_teardown(void* fixture);



static reedkiln_box const box_brcvt = {
  test_brcvt_setup,test_brcvt_teardown
};

static reedkiln_entry const tests_brcvt[] = {
  {"access/brcvt/cycle", test_brcvt_cycle },
  {"access/brcvt/metadata_ptr", test_brcvt_metadata_ptr, 0,&box_brcvt },
  {"access/brcvt/metadata_cycle", test_brcvt_metadata_cycle, 0,&box_brcvt },
  {"access/brcvt/in/none", test_brcvt_zsrtostr_none, 0,&box_brcvt },
  {"access/brcvt/flush", test_brcvt_flush, 0,&box_brcvt },
  {nullptr}
};





int test_brcvt_cycle(void* data)
{
  unsigned int reserve = testfont_rand_uint_range(0,15);
  std::array<tca::brcvt_state*,2> ptr = {};
  (void)data;
  ptr[0] = tca::brcvt_new(reserve);
  ptr[1] = new tca::brcvt_state(reserve);
  std::unique_ptr<tca::brcvt_state> ptr2 =
      text_complex::access::brcvt_unique(reserve);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  tca::brcvt_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_brcvt_setup(void* user_data) {
  return tca::brcvt_new(64,128,16);
}

void test_brcvt_teardown(void* fixture) {
  tca::brcvt_destroy(
      static_cast<tca::brcvt_state*>(fixture)
    );
  return;
}


int test_brcvt_metadata_ptr(void* data)
{
  tca::brcvt_state* const p = (tca::brcvt_state*)data;
  if (p == NULL)
    return Reedkiln_IGNORE;
  reedkiln_assert(&p->get_metadata() != nullptr);
  return Reedkiln_OK;
}

int test_brcvt_metadata_cycle(void* data)
{
  tca::brcvt_state* const p = static_cast<tca::brcvt_state*>(data);
  std::unique_ptr<tca::brcvt_state> const q =
    tca::brcvt_unique(4096,4096,4096);
  std::array<unsigned char,16> text = {};
  int const text_len = testfont_rand_int_range(1,16);
  std::array<unsigned char,256> buf = {};
  unsigned char* buf_end = buf.data();
  reedkiln_memrand(text.data(), text.size());
  if (!p || !q) {
    return Reedkiln_IGNORE;
  }
  /* store */
  {
    tca::brotli_meta& meta = p->get_metadata();
    tca::api_error res = {};
    meta.emplace(text_len, res);
    reedkiln_assert(res == tca::api_error::Success);
    std::memcpy(&meta.at(0)[0], text.data(), text_len);
  }
  /* encode */
  {
    unsigned char dummy[1] = {0};
    unsigned char const *dummy_p = dummy;
    tca::api_error res = tca::brcvt_out(*p,
      dummy, dummy+sizeof(dummy), dummy_p,
      buf.data(), buf.data()+buf.size(), buf_end);
    reedkiln_assert(res == tca::api_error::Partial);
    reedkiln_assert(buf_end <= buf.data()+buf.size());
    res = tca::brcvt_unshift(*p, buf_end, buf.data()+buf.size(), buf_end);
    reedkiln_assert(res >= tca::api_error::Success);
    reedkiln_assert(buf_end <= buf.data()+buf.size());
  }
  /* decode */
  {
    std::array<unsigned char,16> dummy = {};
    unsigned char* dummy_ptr = dummy.data();
    unsigned char const* buf_ptr = buf.data();
    tca::api_error res = tca::brcvt_in(*q, buf.data(), buf_end, buf_ptr,
      dummy.data(), dummy.data()+dummy.size(), dummy_ptr);
    reedkiln_assert(res >= tca::api_error::Success);
  }
  /* inspect */
  {
    tca::brotli_meta const& q_meta = q->get_metadata();
    reedkiln_assert(&q_meta != nullptr);
    reedkiln_assert(q_meta.size() == 1);
    reedkiln_assert(q_meta.at(0).size() == text_len);
    reedkiln_assert(std::memcmp(&q_meta.at(0)[0], text.data(), text_len) == 0);
  }
  return Reedkiln_OK;
}

int test_brcvt_zsrtostr_none(void* data)
{
  tca::brcvt_state* const p = static_cast<tca::brcvt_state*>(data);
  std::array<unsigned char, 128+5> buf = {{12u}};
  std::size_t const len = testfont_rand_size_range(0,128);
  if (!p)
    return Reedkiln_IGNORE;
  /* "compress" some data */if (len == 0) {
    buf[0] = 6;
  } else {
    size_t const r = len - 1;
    unsigned char *const check_buffer = buf.data()+4+len;
    reedkiln_memrand(&buf[4], len);
    buf[1] = static_cast<unsigned char>((r & 31u) << 3);
    buf[2] = static_cast<unsigned char>(r >> 5);
    buf[3] = static_cast<unsigned char>(8 + (r >> 13));
    check_buffer[0] = 3;
  }
  /* extract some data */{
    size_t const total = len > 0 ? len+5 : 1;
    std::array<unsigned char,128> to_buf = {};
    unsigned char* ret = nullptr;
    unsigned char const* src = buf.data();
    tca::api_error res;
    res = tca::brcvt_in(*p, buf.data(), buf.data()+total, src,
      to_buf.data(), to_buf.data()+sizeof(to_buf), ret);
    reedkiln_assert(res == tca::api_error::EndOfFile);
    reedkiln_assert(ret-to_buf.data() == len);
    reedkiln_assert(src-buf.data() == total);
    reedkiln_assert(std::memcmp(to_buf.data(), buf.data()+4, len) == 0);
  }
  return Reedkiln_OK;
}


int test_brcvt_flush(void* data)
{
  tca::brcvt_state* const p = static_cast<tca::brcvt_state*>(data);
  std::unique_ptr<tca::brcvt_state> const q =
    tca::brcvt_unique(4096,4096,4096);
  std::array<unsigned char,16> text = {};
  int const text_len = testfont_rand_int_range(3,16);
  int const flush_len = testfont_rand_int_range(1,text_len-1);
  std::array<unsigned char,256> buf = {};
  unsigned char* buf_end = buf.data();
  reedkiln_memrand(text.data(), text.size());
  if (!p || !q) {
    return Reedkiln_IGNORE;
  }
  /* encode */
  {
    unsigned char const *text_p = text.data();
    tca::api_error res = tca::brcvt_out(*p,
      text.data(), text.data()+flush_len, text_p,
      buf.data(), buf.data()+buf.size(), buf_end);
    reedkiln_assert(res == tca::api_error::Partial);
    reedkiln_assert(buf_end <= buf.data()+buf.size());
    res = tca::brcvt_flush(*p, buf_end, buf.data()+buf.size(), buf_end);
    reedkiln_assert(res >= tca::api_error::Partial);
    reedkiln_assert(buf_end <= buf.data()+buf.size());
    res = tca::brcvt_out(*p,
      text.data()+flush_len, text.data()+text_len, text_p,
      buf_end, buf.data()+buf.size(), buf_end);
    reedkiln_assert(res == tca::api_error::Partial);
    reedkiln_assert(buf_end <= buf.data()+buf.size());
    res = tca::brcvt_unshift(*p, buf_end, buf.data()+buf.size(), buf_end);
    reedkiln_assert(res >= tca::api_error::EndOfFile);
    reedkiln_assert(buf_end <= buf.data()+buf.size());
  }
  /* decode */
  {
    std::array<unsigned char,16> dummy = {};
    unsigned char* dummy_ptr = dummy.data();
    unsigned char const* buf_ptr = buf.data();
    tca::api_error res = tca::brcvt_in(*q, buf.data(), buf_end, buf_ptr,
      dummy.data(), dummy.data()+dummy.size(), dummy_ptr);
    reedkiln_assert(res >= tca::api_error::Success);
    reedkiln_assert(dummy_ptr-dummy.data() == text_len);
    reedkiln_assert(std::memcmp(dummy.data(), text.data(), text_len) == 0);
  }
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln::cxx_main(tests_brcvt, argc, argv, nullptr);
}
