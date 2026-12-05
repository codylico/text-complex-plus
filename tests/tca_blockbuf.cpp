/**
 * @brief Test program for block buffer
 */
#include "testfont.hpp"
#include "text-complex-plus/access/blockbuf.hpp"
#include "reedkiln/reedkiln.h"
#include <vector>
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


static int test_blockbuf_cycle(void* data);
static int test_blockbuf_item(void* data);
static int test_blockbuf_gen(void* data);
static int test_blockbuf_noconv(void* data);
static int test_blockbuf_bypass(void* data);
static int test_blockbuf_add(void* data);
static int test_blockbuf_str_cycle(void* data);
static int test_blockbuf_str_item(void* data);
static void* test_blockbuf_setup(void* user_data);
static void test_blockbuf_teardown(void* fixture);


static reedkiln_box const box_blockbuf = {
  test_blockbuf_setup,test_blockbuf_teardown
};

static reedkiln_entry const tests_blockbuf[] = {
  {"access/blockbuf/cycle", test_blockbuf_cycle },
  {"access/blockbuf/item", test_blockbuf_item, 0, &box_blockbuf },
  {"access/blockbuf/gen", test_blockbuf_gen, 0, &box_blockbuf },
  {"access/blockbuf/noconv", test_blockbuf_noconv, 0, &box_blockbuf },
  {"access/blockbuf/bypass", test_blockbuf_bypass, 0, &box_blockbuf },
  {"access/blockbuf/add", test_blockbuf_add, 0, &box_blockbuf },
  {"access/blockbuf/string/cycle", test_blockbuf_str_cycle },
  {"access/blockbuf/string/item", test_blockbuf_str_item },
  {nullptr}
};





int test_blockbuf_cycle(void* data)
{
  text_complex::access::block_buffer* ptr[2];
  unsigned const block_size = testfont_rand_uint_range(1u,128u);
  unsigned const window_size = testfont_rand_uint_range(128u,512u);
  size_t const chain_length = testfont_rand_size_range(1u,32u);
  bool const bdict_tf = testfont_rand_int_range(0,1)==1;
  (void)data;
  ptr[0] = text_complex::access::blockbuf_new
    (block_size, window_size, chain_length, bdict_tf);
  ptr[1] = new text_complex::access::block_buffer
    (block_size, window_size, chain_length, bdict_tf);
  std::unique_ptr<text_complex::access::block_buffer> ptr2 =
      text_complex::access::blockbuf_unique
          (block_size, window_size, chain_length, bdict_tf);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  reedkiln_assert(ptr[1] != ptr2.get());
  reedkiln_assert(ptr[0]->extent() == window_size);
  reedkiln_assert(ptr[1]->extent() == window_size);
  reedkiln_assert(ptr2->extent() == window_size);
  reedkiln_assert(ptr[0]->capacity() == block_size);
  reedkiln_assert(ptr[1]->capacity() == block_size);
  reedkiln_assert(ptr2->capacity() == block_size);
  text_complex::access::blockbuf_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_blockbuf_setup(void* user_data) {
  unsigned const block_size = testfont_rand_uint_range(1u,128u);
  unsigned const window_size = testfont_rand_uint_range(128u,512u);
  size_t const chain_length = testfont_rand_size_range(1u,32u);
  bool const bdict_tf = testfont_rand_int_range(0,1)==1;
  return text_complex::access::blockbuf_new
          (block_size, window_size, chain_length, bdict_tf);
}

void test_blockbuf_teardown(void* fixture) {
  text_complex::access::blockbuf_destroy(
      static_cast<struct text_complex::access::block_buffer*>(fixture)
    );
  return;
}

int test_blockbuf_item(void* data)
{
  text_complex::access::block_buffer* const p =
    static_cast<text_complex::access::block_buffer*>(data);
  std::size_t const count = testfont_rand_size_range(1, p->capacity());
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* add some stuff */{
    std::array<unsigned char,128> buf = {};
    reedkiln_memrand(buf.data(), count);
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->write(buf.data(), count);
#else
    text_complex::access::api_error ae;
    p->write(buf.data(), count, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == count);
  }
  return Reedkiln_OK;
}

int test_blockbuf_bypass(void* data)
{
  text_complex::access::block_buffer* const p =
    static_cast<text_complex::access::block_buffer*>(data);
  std::size_t const count = p->capacity();
  std::array<unsigned char,3> buf = {};
  if (p == nullptr || count < buf.size())
    return Reedkiln_IGNORE;
  /* build the text */{
    std::size_t i;
    reedkiln_memrand(buf.data(), buf.size());
    for (unsigned char& ch : buf) {
      ch = (ch&3u)|80u;
    }
  }
  /* add to slide ring */{
    std::size_t bypass_count;
#if !(defined TextComplexAccessP_NO_EXCEPT)
    bypass_count = p->bypass(buf.data(), buf.size());
#else
    text_complex::access::api_error ae;
    bypass_count = p->bypass(buf.data(), buf.size(), ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == 0);
    reedkiln_assert(bypass_count == buf.size());
  }
  /* add to input */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->write(buf.data(), buf.size());
#else
    text_complex::access::api_error ae;
    p->write(buf.data(), buf.size(), ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == buf.size());
  }
  /* */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->flush();
#else
    text_complex::access::api_error ae;
    p->flush(ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == 0);
  }
  /* inspect */{
    unsigned char const copy_cmd[] = {131u, 128u, 2u};
    text_complex::access::block_string const& output = p->str();
    reedkiln_assert(output.size() == 3);
    reedkiln_assert(output.data());
    reedkiln_assert(std::memcmp(output.data(), copy_cmd, 3) == 0);
  }
  return Reedkiln_OK;
}

int test_blockbuf_gen(void* data)
{
  text_complex::access::block_buffer* const p =
    static_cast<text_complex::access::block_buffer*>(data);
  std::size_t const count = p->capacity();
  std::array<unsigned char,128> buf = {};
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* build the text */{
    std::size_t i;
    reedkiln_memrand(buf.data(), count);
    for (i = 0; i < count; ++i) {
      buf[i] = (buf[i]&3u)|80u;
    }
  }
  /* add to input */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->write(buf.data(), count);
#else
    text_complex::access::api_error ae;
    p->write(buf.data(), count, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == count);
  }
  /* */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->flush();
#else
    text_complex::access::api_error ae;
    p->flush(ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == 0);
  }
  /* inspect */{
    text_complex::access::block_string const& output = p->str();
    reedkiln_assert(output.size() > 0);
    reedkiln_assert(output.data());
    /* parse the command buffer */{
      std::vector<unsigned char> inflated_buf;
      for (unsigned i = 0; i < output.size(); ++i) {
        unsigned n = {};
        unsigned char s80 = output[i]&0x80;
        if (output[i] & 0x40) {
          reedkiln_assert(i+2 <= output.size());
          n = ((output[i]&0x3f)*256)+output[i+1];
          i += 2;
        } else {
          n = output[i]&0x3f;
          i += 1;
        }
        if (s80) {
          unsigned backward = {};
          unsigned x = {};
          reedkiln_assert(i+2 <= output.size());
          reedkiln_assert((output[i]&0xC0) == 0x80) /* short distance */;
          backward = (output[i]&0x3f)*256 + output[i+1] + 1;
          reedkiln_assert(backward <= inflated_buf.size());
          for (x = 0; x < n; ++x) {
            inflated_buf.push_back
              (inflated_buf[inflated_buf.size()-backward]);
          }
          i += 1;
        } else {
          for (unsigned x = 0; x < n; ++x, ++i) {
            reedkiln_assert(i < output.size());
            inflated_buf.push_back(output[i]);
          }
          i -= 1;
        }
      }
      reedkiln_assert(inflated_buf.size() == count);
      reedkiln_assert(std::memcmp(inflated_buf.data(), buf.data(), count) == 0);
    }
  }
  /* clear */{
    p->clear_output();
    reedkiln_assert(p->str().size() == 0);
  }
  return Reedkiln_OK;
}

int test_blockbuf_noconv(void* data)
{
  text_complex::access::block_buffer* const p =
    static_cast<text_complex::access::block_buffer*>(data);
  std::size_t const count = p->capacity();
  std::array<unsigned char,128> buf = {};
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* build the text */{
    std::size_t i;
    reedkiln_memrand(buf.data(), count);
    for (i = 0; i < count; ++i) {
      buf[i] = (buf[i]&3u)|80u;
    }
  }
  /* add to input */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->write(buf.data(), count);
#else
    text_complex::access::api_error ae;
    p->write(buf.data(), count, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->input_size() == count);
  }
  /* */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    p->noconv_block();
#else
    text_complex::access::api_error ae;
    p->noconv_block(ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    p->clear_input();
    reedkiln_assert(p->input_size() == 0);
  }
  /* inspect */{
    text_complex::access::block_string const& output = p->str();
    reedkiln_assert(output.size() > 0);
    reedkiln_assert(output.data());
    reedkiln_assert(std::memcmp(output.data(), buf.data(), output.size()) == 0);
  }
  return Reedkiln_OK;
}

int test_blockbuf_add(void* data)
{
  text_complex::access::block_buffer* const p =
    static_cast<text_complex::access::block_buffer*>(data);
  int const add_count = testfont_rand_int_range(1,64);
  std::array<unsigned char,64> buf = {};
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* fill the buffer */{
    reedkiln_memrand(buf.data(), add_count);
  }
  /* add to slide ring */{
    std::size_t bypass_count;
#if !(defined TextComplexAccessP_NO_EXCEPT)
    bypass_count = p->bypass(buf.data(), add_count);
#else
    text_complex::access::api_error ae;
    bypass_count = p->bypass(buf.data(), add_count, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(bypass_count == add_count);
  }
  /* check the stored bytes */{
    for (int j = 0; j < add_count; ++j) {
      int const i = add_count-j-1;
      unsigned char ch;
#if !(defined TextComplexAccessP_NO_EXCEPT)
      ch = p->peek(i);
#else
      text_complex::access::api_error ae;
      ch = p->peek(i, ae);
      reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
      reedkiln_assert(ch == buf[j]);
    }
  }
  return Reedkiln_OK;
}



int test_blockbuf_str_cycle(void* data)
{
  text_complex::access::block_string str;
  unsigned size = testfont_rand_uint_range(1,99);
  (void)data;
#if !(defined TextComplexAccessP_NO_EXCEPT)
  str.reserve(size);
#else
  /* */{
    text_complex::access::api_error ae;
    str.reserve(size, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
  }
#endif /*TextComplexAccessP_NO_EXCEPT*/
  reedkiln_assert(str.data());
  return Reedkiln_OK;
}

int test_blockbuf_str_item(void* data)
{
  text_complex::access::block_string str;
  int const size = testfont_rand_int_range(1,64);
  int const next_size = testfont_rand_int_range(1,64);
  std::array<unsigned char,64> buf = {};
  (void)data;
  /* add some items */{
    reedkiln_memrand(buf.data(), size);
    for (int i = 0; i < size; ++i) {
#if !(defined TextComplexAccessP_NO_EXCEPT)
      str.push_back(buf[i]);
#else
      text_complex::access::api_error ae;
      str.push_back(buf[i], ae);
      reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    }
  }
  /* inspect */{
    reedkiln_assert(str.size() == size);
    reedkiln_assert(str.capacity() >= size);
    reedkiln_assert(str.data());
    reedkiln_assert(std::memcmp(str.data(), buf.data(), size) == 0);
    reedkiln_assert(std::memcmp(&str[0], buf.data(), size) == 0);
  }
  /* resize */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    str.resize(next_size, 0);
#else
    text_complex::access::api_error ae;
    str.resize(next_size, 0, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* inspect */{
    int const min_size = (next_size<size) ? next_size : size;
    reedkiln_assert(str.size() == next_size);
    reedkiln_assert(str.capacity() >= next_size);
    reedkiln_assert(str.data());
    reedkiln_assert(std::memcmp(str.data(), buf.data(), min_size) == 0);
  }
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  return reedkiln::cxx_main(tests_blockbuf, argc, argv, nullptr);
}
