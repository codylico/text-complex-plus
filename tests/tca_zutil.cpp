
#include "testfont.hpp"
#include "text-complex-plus/access/zutil.hpp"
#include "reedkiln/reedkiln.h"
#include <vector>
#include <array>
#include <cstddef>



static int test_zutil_adler32(void* data);
static int test_zutil_adler32_long(void* data);

static reedkiln_entry const tests_zutil[] = {
  {"access/zutil/adler32", test_zutil_adler32 },
  {"access/zutil/adler32/long", test_zutil_adler32_long },
  {nullptr}
};



static
unsigned long int test_adler32(unsigned char* b, std::size_t n);
  


unsigned long int test_adler32(unsigned char* b, std::size_t n) {
  unsigned long int s1 = 1u;
  unsigned long int s2 = 0u;
  size_t i;
  for (i = 0u; i < n; ++i) {
    s1 += b[i];
    s1 %= 65521;
    s2 += s1;
    s2 %= 65521;
  }
  return s1+(s2*65536);
}



int test_zutil_adler32(void* data)
{
  std::array<unsigned char,256> buf = {};
  std::size_t const len = testfont_rand_size_range(0,256);
  std::array<unsigned long int,2> checksums = {};
  (void)data;
  reedkiln_memrand(buf.data(), len);
  checksums[0] = test_adler32(buf.data(), len);
  checksums[1] = text_complex::access::zutil_adler32(len, buf.data());
  reedkiln_assert(checksums[1] == checksums[0]);
  return Reedkiln_OK;
}

int test_zutil_adler32_long(void* data)
{
  std::vector<unsigned char> buf;
  std::size_t const len = testfont_rand_size_range(0,32767);
  std::array<unsigned long int,3> checksums = {};
  (void)data;
  buf.resize(len);
  reedkiln_memrand(buf.data(), len);
  checksums[0] = test_adler32(&buf[0], len);
  checksums[1] = text_complex::access::zutil_adler32(len, &buf[0]);
  /* compute by parts */{
    text_complex::access::uint32 chk = 1;
    for (std::size_t i = 0; i < len; i += 200) {
      std::size_t const part_len = (len-i > 200) ? 200 : len-i;
      chk = text_complex::access::zutil_adler32(part_len, &buf[i], chk);
    } 
    checksums[2] = chk;
  }
  reedkiln_assert(checksums[1] == checksums[0]);
  reedkiln_assert(checksums[2] == checksums[0]);
  return Reedkiln_OK;
}




int main(int argc, char **argv) {
  return reedkiln_main(tests_zutil, argc, argv, nullptr);
}
