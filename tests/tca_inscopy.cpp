/**
 * @brief Test program for insert copy table
 */
#include "testfont.hpp"
#include "text-complex-plus/access/inscopy.hpp"
#include "reedkiln/log.h"
#include "reedkiln/reedkiln.h"
#include <ostream>
#include <array>
#include <string>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

static int test_inscopy_cycle(void* data);
static int test_inscopy_item(void* data);
static int test_inscopy_item_c(void* data);
static int test_inscopy_lengthsort(void* data);
static int test_inscopy_codesort(void* data);
static int test_inscopy_encode(void* data);
static void* test_inscopy_setup(void* user_data);
static void test_inscopy_teardown(void* fixture);
static unsigned long int test_inscopy_rand_length25(void);


static reedkiln_box const box_inscopy = {
  test_inscopy_setup,test_inscopy_teardown
};

static reedkiln_entry const tests_inscopy[] = {
  {"access/inscopy/cycle", test_inscopy_cycle },
  {"access/inscopy/item", test_inscopy_item, 0,&box_inscopy },
  {"access/inscopy/item_const", test_inscopy_item_c, 0,&box_inscopy },
  {"access/inscopy/lengthsort", test_inscopy_lengthsort, 0,&box_inscopy },
  {"access/inscopy/codesort", test_inscopy_codesort, 0,&box_inscopy },
  {"access/inscopy/encode", test_inscopy_encode, 0,&box_inscopy },
  {nullptr}
};




unsigned long int test_inscopy_rand_length25(void) {
  /*
   * Non-uniform sampling of ranges [0,8192) | [8192,16801792)
   */
  unsigned long int const out = testfont_rand_uint_range(0u,16391u);
  constexpr unsigned long int remap_diff = 16777216lu - 8192lu;
  return (out >= 8192u)
    ? ((out<<11) + testfont_rand_uint_range(0u,2047u) - remap_diff)
    : out;
}

int test_inscopy_cycle(void* data)
{
  std::array<tca::insert_copy_table*,2> ptr = {};
  (void)data;
  std::size_t const t = testfont_rand_size_range(0u,256u);
  ptr[0] = text_complex::access::inscopy_new(t);
  ptr[1] = new text_complex::access::insert_copy_table(t);
  std::unique_ptr<text_complex::access::insert_copy_table> ptr2 =
      text_complex::access::inscopy_unique(t);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  reedkiln_assert(ptr[1] != ptr2.get());
  text_complex::access::inscopy_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_inscopy_setup(void* user_data) {
  text_complex::access::insert_copy_preset const t =
      static_cast<text_complex::access::insert_copy_preset>(
          testfont_rand_int_range(0,2)
        );
  std::unique_ptr<text_complex::access::insert_copy_table> p =
    text_complex::access::inscopy_unique();
  if (p) {
    try {
      text_complex::access::inscopy_preset(*p, t);
    } catch (text_complex::access::api_exception const& ae) {
      reedkiln::cxx_log() << "setup api_exception: \"" << ae.what() << "\"";
      p.reset(nullptr);
    }
  }
  return p.release();
}

void test_inscopy_teardown(void* fixture) {
  text_complex::access::inscopy_destroy(
      static_cast<struct text_complex::access::insert_copy_table*>(fixture)
    );
  return;
}

int test_inscopy_item(void* data)
{
  text_complex::access::insert_copy_table* const p =
    static_cast<text_complex::access::insert_copy_table*>(data);
  text_complex::access::insert_copy_table const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* consistency check */{
    std::size_t const i = testfont_rand_size_range(0,p->size());
    reedkiln_assert(&(*p)[i] == &(*p_c)[i]);
  }
  switch (p->size()) {
  case 286: /* Deflate */
    {
      /* test literals */{
        std::size_t const i = testfont_rand_size_range(0,255);
        struct text_complex::access::insert_copy_row& row = (*p)[i];
        reedkiln_assert(row.type == text_complex::access::insert_copy_type::Literal);
        reedkiln_assert(row.code == i);
      }
      /* test stop */{
        struct text_complex::access::insert_copy_row& row = (*p)[256];
        reedkiln_assert(row.type == text_complex::access::insert_copy_type::Stop);
        reedkiln_assert(row.code == 256u);
      }
      /* test length */{
        std::size_t i = testfont_rand_size_range(257,285);
        struct text_complex::access::insert_copy_row& row = (*p)[i];
        reedkiln_assert
          ( (static_cast<unsigned char>(row.type)&127u) ==
            static_cast<unsigned char>(
              text_complex::access::insert_copy_type::Copy
            ));
        reedkiln_assert(row.code == i);
        reedkiln_assert(row.insert_bits <= 5);
        reedkiln::cxx_log() << "; ["<<i<<"]={"
          << row.insert_bits << " *" << row.insert_first <<"}";
      }
    }break;
  case 704: /* Brotli Insert-Copy */
    {
      std::size_t i = testfont_rand_size_range(0,703);
      struct text_complex::access::insert_copy_row& row = (*p)[i];
      reedkiln_assert(row.code == i);
      reedkiln_assert(row.zero_distance_tf == i<128);
      reedkiln_assert(row.type == tca::insert_copy_type::InsertCopy);
      reedkiln::cxx_log() << "; ["<<i<<"]={"
        <<row.insert_bits<<"*"<<row.insert_first<<","
        <<row.copy_bits<<"*"<<row.copy_first<<"}";
    }break;
  case 26: /* Brotli Block Count */
    {
      std::size_t i = testfont_rand_size_range(0,25);
      struct text_complex::access::insert_copy_row& row = (*p)[i];
      reedkiln_assert(row.type == tca::insert_copy_type::BlockCount);
      reedkiln_assert(row.code == i);
      reedkiln_assert(row.insert_bits <= 24);
      reedkiln::cxx_log() << "; ["<<i<<"]={"
        <<row.insert_bits<<"*"<<row.insert_first<<"}";
    }break;
  default:
    reedkiln::cxx_log() << "Unexpected table length "<<p->size()<<".";
    reedkiln_fail();
  }
  return Reedkiln_OK;
}

int test_inscopy_item_c(void* data)
{
  text_complex::access::insert_copy_table const* const p =
    static_cast<text_complex::access::insert_copy_table*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  switch (p->size()) {
  case 286: /* Deflate */
    {
      /* test literals */{
        struct text_complex::access::insert_copy_row const& row =
          (*p)[testfont_rand_size_range(0,255)];
        reedkiln_assert(row.type == text_complex::access::insert_copy_type::Literal);
      }
      /* test stop */{
        struct text_complex::access::insert_copy_row const& row = (*p)[256];
        reedkiln_assert(row.type == tca::insert_copy_type::Stop);
      }
      /* test length */{
        std::size_t i = testfont_rand_size_range(257,285);
        struct text_complex::access::insert_copy_row const& row = (*p)[i];
        reedkiln_assert
          ( (static_cast<unsigned char>(row.type)&127) ==
            static_cast<unsigned char>(
                text_complex::access::insert_copy_type::Copy
            ));
        reedkiln_assert(row.insert_bits <= 5);
        reedkiln::cxx_log() << "; ["<<i<<"]={"
          << row.insert_bits << " *" << row.insert_first <<"}";
      }
    }break;
  case 704: /* Brotli Insert-Copy */
    {
      std::size_t i = testfont_rand_size_range(0,703);
      struct text_complex::access::insert_copy_row const& row = (*p)[i];
      reedkiln_assert(row.zero_distance_tf == i<128);
      reedkiln_assert(row.type == tca::insert_copy_type::InsertCopy);
      reedkiln::cxx_log() << "; ["<<i<<"]={"
        <<row.insert_bits<<"*"<<row.insert_first<<","
        <<row.copy_bits<<"*"<<row.copy_first<<"}";
    }break;
  case 26: /* Brotli Block Count */
    {
      std::size_t i = testfont_rand_size_range(0,25);
      struct text_complex::access::insert_copy_row const& row = (*p)[i];
      reedkiln_assert(row.type == tca::insert_copy_type::BlockCount);
      reedkiln_assert(row.code == i);
      reedkiln_assert(row.insert_bits <= 24);
      reedkiln::cxx_log() << "; ["<<i<<"]={"
        <<row.insert_bits<<"*"<<row.insert_first<<"}";
    }break;
  default:
    reedkiln::cxx_log() << "Unexpected table length "<<p->size()<<".";
    reedkiln_fail();
  }
  return Reedkiln_OK;
}

int test_inscopy_codesort(void* data)
{
  text_complex::access::insert_copy_table* const p =
    static_cast<text_complex::access::insert_copy_table*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* run code-sort */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    text_complex::access::inscopy_codesort(*p);
#else
    text_complex::access::api_error ae;
    text_complex::access::inscopy_codesort(*p, ae);
    reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* inspect */if (p->size() >= 2) {
    size_t i = testfont_rand_size_range(0,p->size()-2);
    text_complex::access::insert_copy_row const& first = (*p)[i];
    text_complex::access::insert_copy_row const& second = (*p)[i+1];
    reedkiln_assert(first.code < second.code);
  }
  return Reedkiln_OK;
}

int test_inscopy_lengthsort(void* data)
{
  text_complex::access::insert_copy_table* const p =
    static_cast<text_complex::access::insert_copy_table*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* run length-sort */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    text_complex::access::inscopy_lengthsort(*p);
#else
    text_complex::access::api_error ae;
    text_complex::access::inscopy_lengthsort(*p, ae);
    reedkiln_assert(ae == tca::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* inspect */if (p->size() >= 2) {
    size_t i = testfont_rand_size_range(0,p->size()-2);
    text_complex::access::insert_copy_row const& first = (*p)[i];
    text_complex::access::insert_copy_row const& second = (*p)[i+1];
    if (first.zero_distance_tf != second.zero_distance_tf) {
      reedkiln_assert(!first.zero_distance_tf);
      reedkiln_assert(second.zero_distance_tf);
    } else if (first.insert_first != second.insert_first) {
      reedkiln_assert(first.insert_first < second.insert_first);
    } else {
      reedkiln_assert(first.copy_first <= second.copy_first);
    }
  }
  return Reedkiln_OK;
}

struct InsCopyInput
{
  unsigned long int ins_len;
  unsigned long int cpy_len;
  bool zero_dist;
  std::string text() const
  {
    return "(i "+std::to_string(ins_len)+" c "+std::to_string(cpy_len)
      +(zero_dist?" z":"")+std::string(")");
  }
};

static std::string describe_row(InsCopyInput const& input, tca::insert_copy_row const& row, bool with_insert = false)
{
  unsigned long int const ins_extra = input.ins_len - row.insert_first;
  unsigned long int const cpy_extra = input.cpy_len - row.copy_first;
  std::string pre_out = "<"+std::to_string(row.code)+", ";
  if (with_insert)
    pre_out += (std::to_string(ins_extra)+":"+std::to_string(row.insert_bits));
  return pre_out
    +", "+std::to_string(cpy_extra)+":"+std::to_string(row.copy_bits)
    +(row.zero_distance_tf?" z>":">");
}

int test_inscopy_encode(void* data)
{
  /*
   * DEFLATE insert max: 258
   * Brotli insert max: 16799809
   * Brotli copy max: 16779333
   * Brotli block-count max: 16793840
   */
  constexpr std::size_t not_found = static_cast<std::size_t>(-1);
  text_complex::access::insert_copy_table* const p =
    static_cast<text_complex::access::insert_copy_table*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* run length-sort */{
    text_complex::access::api_error ae;
    text_complex::access::inscopy_lengthsort(*p, ae);
    if (ae != text_complex::access::api_error::Success)
      return Reedkiln_IGNORE;
  }
  switch (p->size()) {
  case 704: /* Brotli insert-copy pairs */{
      unsigned long int const ins_len = test_inscopy_rand_length25();
      unsigned long int const cpy_len = test_inscopy_rand_length25();
      bool const zero_dist = (testfont_rand_int_range(0,1) != 0);
      bool const expect_success =
        (ins_len <= 16799809ul && cpy_len >= 2 && cpy_len <= 16779333ul);
      std::size_t encode_index =
        text_complex::access::inscopy_encode(*p, ins_len, cpy_len, zero_dist);
      if ((encode_index == not_found) && zero_dist) {
        reedkiln::cxx_log() << "Retrying without zero distance";
        encode_index =
          text_complex::access::inscopy_encode(*p, ins_len, cpy_len);
      }
      InsCopyInput input{ins_len, cpy_len, zero_dist};
      if ((encode_index != not_found) == expect_success) {
        if (expect_success) {
          text_complex::access::insert_copy_row const& row =
            (*p)[encode_index];
          unsigned long int const ins_extra = ins_len - row.insert_first;
          unsigned long int const cpy_extra = cpy_len - row.copy_first;
          reedkiln::cxx_log() << "; Encode "
            << input.text() << " as " << describe_row(input, row, true);
        } else {
          reedkiln::cxx_log() << "; Encode " << input.text()
            << " properly rejected.";
        }
      } else {
        reedkiln::cxx_log() << "Table row "<<encode_index
          <<" selected for "<<(expect_success?"valid":"impossible")
          <<" configuration "<<input.text()<<".";
        reedkiln_fail();
      }
    }break;
  case 286: /* DEFLATE */{
      unsigned long int const cpy_len = testfont_rand_uint_range(0u,260u);
      bool const expect_success = (cpy_len >= 3 && cpy_len <= 258);
      std::size_t const encode_index =
        text_complex::access::inscopy_encode(*p, 0u, cpy_len);
      InsCopyInput input{0, cpy_len};
      if ((encode_index != not_found) == expect_success) {
        if (expect_success) {
          text_complex::access::insert_copy_row const& row =
            (*p)[encode_index];
          unsigned long int const cpy_extra = cpy_len - row.copy_first;
          reedkiln::cxx_log() << "Encode (copy: "<<cpy_len<< ") as "<<describe_row(input, row);
        } else {
          reedkiln::cxx_log() << "Encode (copy: "<<cpy_len<<") properly rejected.";
        }
      } else {
        reedkiln::cxx_log() << "Table row "<<encode_index
          <<" selected for "<<(expect_success?"valid":"impossible")
          <<" configuration "<<input.text()<<".";
        reedkiln_fail();
      }
    }break;
  case 26: /* Brotli block counts */{
      unsigned long int const block_len = test_inscopy_rand_length25();
      bool const expect_success = (block_len >= 1 && block_len <= 16793840ul);
      std::size_t const encode_index =
        text_complex::access::inscopy_encode(*p, block_len, 0u);
      InsCopyInput input{block_len};
      if ((encode_index != not_found) == expect_success) {
        if (expect_success) {
          text_complex::access::insert_copy_row const& row = (*p)[encode_index];
          unsigned long int const block_extra = block_len - row.insert_first;
          reedkiln::cxx_log() << "Encode (block-count: " << block_len << ") as " << describe_row(input, row, true);
        } else {
          reedkiln::cxx_log() << "Encode (block-count: "<<block_len<<") properly rejected.";
        }
      } else {
        reedkiln::cxx_log() << "Table row "<<encode_index
          <<" selected for "<<(expect_success?"valid":"impossible")
          <<" configuration (block-count: "<<block_len<<").";
        reedkiln_fail();
      }
    }break;
  }
  return Reedkiln_OK;
}




int main(int argc, char **argv) {
  return reedkiln_main(tests_inscopy, argc, argv, nullptr);
}
