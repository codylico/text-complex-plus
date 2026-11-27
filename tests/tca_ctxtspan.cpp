/**
 * @brief Test program for context map
 */
#include "testfont.hpp"
#include "text-complex-plus/access/ctxtspan.hpp"
#include "reedkiln/reedkiln.h"
#include <vector>
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


static int test_ctxtspan_guess(void* data);
static int test_ctxtspan_guess_lsb(void* data);
static int test_ctxtspan_guess_msb(void* data);
static int test_ctxtspan_guess_utf8(void* data);
static int test_ctxtspan_guess_signed(void* data);
static int test_ctxtspan_subdivide(void* data);


static reedkiln_entry const tests_ctxtspan[] = {
  {"access/ctxtspan/guess", test_ctxtspan_guess },
  {"access/ctxtspan/guess/lsb", test_ctxtspan_guess_lsb },
  {"access/ctxtspan/guess/msb", test_ctxtspan_guess_msb },
  {"access/ctxtspan/guess/utf8", test_ctxtspan_guess_utf8 },
  {"access/ctxtspan/guess/signed", test_ctxtspan_guess_signed },
  {"access/ctxtspan/subdivide", test_ctxtspan_subdivide },
  {nullptr}
};


namespace tca = text_complex::access;


int test_ctxtspan_guess(void* data)
{
  tca::context_score score = {};
  std::array<unsigned char,32> buf = {};
  (void)data;
  reedkiln_memrand(buf.data(), buf.size());
  tca::ctxtspan_guess(score, buf.data(), buf.size());
  reedkiln_assert(score.vec[0] || score.vec[1] || score.vec[2] || score.vec[3]);
  return Reedkiln_OK;
}


int test_ctxtspan_guess_lsb(void* data)
{
  tca::context_score score = {};
  std::array<unsigned char,32> buf = {};
  (void)data;
  reedkiln_memrand(buf.data(), buf.size());
  for (int i = 0; i < sizeof(buf); ++i)
    buf[i] &= 63;
  tca::ctxtspan_guess(score, buf.data(), buf.size());
  reedkiln_assert(score[tca::context_map_mode::LSB6] > score[tca::context_map_mode::MSB6]);
  return Reedkiln_OK;
}

int test_ctxtspan_guess_msb(void* data)
{
  tca::context_score score = {};
  std::array<unsigned char,32> buf = {};
  (void)data;
  reedkiln_memrand(buf.data(), buf.size());
  for (int i = 0; i < sizeof(buf); ++i)
    buf[i] &= 252;
  tca::ctxtspan_guess(score, buf.data(), buf.size());
  reedkiln_assert(score[tca::context_map_mode::MSB6] > score[tca::context_map_mode::LSB6]);
  return Reedkiln_OK;
}

int test_ctxtspan_guess_utf8(void* data)
{
  tca::context_score score = {};
  std::array<unsigned char,32> buf = {};
  (void)data;
  reedkiln_memrand(buf.data(), buf.size());
  for (int i = 0; i < buf.size(); ++i) {
    if ((buf[i] & 0x80) && (i < buf.size()-1)) {
      buf[i] = (buf[i] | 0xC0) & 0xDF;
      i += 1;
      buf[i] = (buf[i] | 0x80) & 0xBF;
    } else {
      buf[i] &= 0x7F;
    }
  }
  tca::ctxtspan_guess(score, buf.data(), buf.size());
  reedkiln_assert(score[tca::context_map_mode::UTF8] > score[tca::context_map_mode::LSB6]);
  return Reedkiln_OK;
}


int test_ctxtspan_guess_signed(void* data)
{
  tca::context_score score = {};
  std::array<unsigned char,32> buf = {};
  (void)data;
  reedkiln_memrand(buf.data(), buf.size());
  bool const sign = (buf[0] & 128) != 0;
  if (sign) {
    for (int i = 1; i < sizeof(buf); ++i)
      buf[i] |= 224;
  } else {
    for (int i = 1; i < sizeof(buf); ++i)
      buf[i] &= 31;
  }
  tca::ctxtspan_guess(score, buf.data(), buf.size());
  if (sign) {
    reedkiln_assert(score[tca::context_map_mode::Signed] > score[tca::context_map_mode::UTF8]);
  }
  reedkiln_assert(score[tca::context_map_mode::Signed] > score[tca::context_map_mode::MSB6]);
  return Reedkiln_OK;
}

int test_ctxtspan_subdivide(void* data)
{
  std::array<unsigned char,32> buf = {};
  unsigned len = reedkiln_rand()%33;
  tca::context_span spans = {};
  (void)data;
  reedkiln_memrand(buf.data(), buf.size());
  ctxtspan_subdivide(spans, buf.data(), len, 0);
  reedkiln_assert(spans.count <= tca::CtxtSpan_Size);
  reedkiln_assert(spans.total_bytes == len);
  for (std::size_t i = 0; i < spans.count; ++i) {
    std::size_t next;
    if (i == spans.count-1)
      next = spans.total_bytes;
    else
      next = spans.offsets[i+1];
    reedkiln_assert(spans.offsets[i] < next);
    reedkiln_assert(spans.modes[i] < tca::context_map_mode::ModeMax);
  }
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln::cxx_main(tests_ctxtspan, argc, argv, nullptr);
}
