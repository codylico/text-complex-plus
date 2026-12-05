/**
 * @brief Test program for prefix list
 */
#include "testfont.hpp"
#include "text-complex-plus/access/fixlist.hpp"
#include "reedkiln/reedkiln.h"
#include "reedkiln/log.h"
#include <iomanip>
#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

static int test_fixlist_cycle(void* data);
static int test_fixlist_item(void* data);
static int test_fixlist_gen_codes(void* data);
static int test_fixlist_gen_lengths(void* data);
static int test_fixlist_preset(void* data);
static int test_fixlist_hist_cycle(void* data);
static int test_fixlist_hist_item(void* data);
static int test_fixlist_codesort(void* data);
static void* test_fixlist_setup(void* user_data);
static void* test_fixlist_gen_setup(void* user_data);
static void* test_fixlist_len_setup(void* user_data);
static void test_fixlist_teardown(void* fixture);
static void* test_fixlist_hist_setup(void* user_data);
static void test_fixlist_hist_teardown(void* fixture);




static reedkiln_box const box_fixlist = {
  test_fixlist_setup,test_fixlist_teardown
};
static reedkiln_box const box_fixlist_gen = {
  test_fixlist_gen_setup,test_fixlist_teardown
};
static reedkiln_box const box_fixlist_len = {
  test_fixlist_len_setup,test_fixlist_teardown
};
static reedkiln_box const box_fixlist_hist = {
  test_fixlist_hist_setup,test_fixlist_teardown
};



static reedkiln_entry const tests_fixlist[] = {
  {"access/fixlist/cycle", test_fixlist_cycle },
  {"access/fixlist/item", test_fixlist_item, 0,&box_fixlist },
  {"access/fixlist/gen_codes", test_fixlist_gen_codes, 0,&box_fixlist_gen },
  {"access/fixlist/gen_lengths", test_fixlist_gen_lengths, 0,&box_fixlist_len },
  {"access/fixlist/preset", test_fixlist_preset, 0,&box_fixlist },
  {"access/fixlist/codesort", test_fixlist_codesort, 0,&box_fixlist_gen },
  {"access/fixlist/histogram/cycle", test_fixlist_hist_cycle },
  {"access/fixlist/histogram/item", test_fixlist_hist_item, 0,&box_fixlist_hist },
  {nullptr}
};





int test_fixlist_cycle(void* data)
{
  std::array<tca::prefix_list*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::fixlist_new(288);
  ptr[1] = new text_complex::access::prefix_list(288);
  std::unique_ptr<text_complex::access::prefix_list> ptr2 =
      text_complex::access::fixlist_unique(288);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  text_complex::access::fixlist_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_fixlist_setup(void* ) {
  return text_complex::access::fixlist_new(testfont_rand_size_range(4,256));
}


void* test_fixlist_gen_setup(void* user_data)
{
  auto const& params = *static_cast<tcmplxAtest_arg*>(user_data);
  tcmplxAtest_fixlist_lex lex;
  text_complex::access::prefix_list* out;
  if (lex.start(params.prefixes.c_str())) {
    lex.start("3*5,2,4*2");
  }
  out = text_complex::access::fixlist_new(lex.size());
  if (out) {
    size_t i;
    for (i = 0; i < lex.size(); ++i) {
      (*out)[i].len = lex.next();
      (*out)[i].value = i;
    }
  }
  return out;
}

void* test_fixlist_len_setup(void* user_data)
{
  auto const& params = *static_cast<tcmplxAtest_arg*>(user_data);
  tcmplxAtest_fixlist_lex lex;
  text_complex::access::prefix_list* out;
  int const start_res = lex.start(params.frequencies.c_str());
  out = text_complex::access::fixlist_new
    (start_res ==0? lex.size() : testfont_rand_size_range(2,384));
  if (!out) {
    return nullptr;
  } else if (start_res != 0) {
    size_t const len = out->size();
    size_t i;
    /* generate random */
    for (i = 0; i < len; ++i) {
      (*out)[i].len = static_cast<unsigned short>(testfont_rand_int_range(0,32));
      (*out)[i].value = i;
    }
  } else {
    size_t i;
    for (i = 0; i < lex.size(); ++i) {
      (*out)[i].len = lex.next();
      (*out)[i].value = i;
    }
  }
  return out;
}


void test_fixlist_teardown(void* fixture) {
  text_complex::access::fixlist_destroy(
      static_cast<text_complex::access::prefix_list*>(fixture)
    );
  return;
}

int test_fixlist_item(void* data)
{
  text_complex::access::prefix_list* const p =
    static_cast<text_complex::access::prefix_list*>(data);
  text_complex::access::prefix_list const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  struct text_complex::access::prefix_line const* dsp[4];
  std::size_t sz = p->size();
  reedkiln_assert(sz >= 4);
  reedkiln_assert(sz <= 256);
  std::size_t i = testfont_rand_size_range(0,static_cast<int>(sz)-1);
  dsp[0] = &(*p)[i];
  dsp[1] = &(*p_c)[i];
  dsp[2] = &p->at(i);
  dsp[3] = &p_c->at(i);
  reedkiln_assert(dsp[0]);
  reedkiln_assert(dsp[0] == dsp[1]);
  reedkiln_assert(dsp[0] == dsp[2]);
  reedkiln_assert(dsp[0] == dsp[3]);
  return Reedkiln_OK;
}

int test_fixlist_gen_codes(void* data)
{
  text_complex::access::prefix_list* const p =
    static_cast<text_complex::access::prefix_list*>(data);
  text_complex::access::prefix_list const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
#if !(defined TextComplexAccessP_NO_EXCEPT)
  text_complex::access::fixlist_gen_codes(*p);
#else
  text_complex::access::api_error ae;
  text_complex::access::fixlist_gen_codes(*p, ae);
  reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  /* inspect the new codes */{
    std::size_t const len = p->size();
    reedkiln::cxx_log() << "total "<<len;
    for (std::size_t i = 0; i < len; ++i) {
      struct text_complex::access::prefix_line const& line = (*p)[i];
      reedkiln::cxx_log() << "; ["<<i<<"]={"
        <<std::hex<<line.code<<" l "<<std::dec<<line.len
        <<" v "<<line.value<<"}";
      reedkiln_assert((line.code>>(line.len)) == 0u);
    }
  }
  return Reedkiln_OK;
}

int test_fixlist_codesort(void* data)
{
  text_complex::access::prefix_list* const p =
    static_cast<text_complex::access::prefix_list*>(data);
  text_complex::access::prefix_list const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    text_complex::access::fixlist_gen_codes(*p);
#else
    text_complex::access::api_error ae;
    text_complex::access::fixlist_gen_codes(*p, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* sort the codes */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    text_complex::access::fixlist_codesort(*p);
#else
    text_complex::access::api_error ae;
    text_complex::access::fixlist_codesort(*p, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  /* inspect the new codes */if (p_c->size() > 1) {
    size_t i;
    size_t const len = p_c->size()-1;
    for (i = 0; i < len; ++i) {
      struct text_complex::access::prefix_line const& line = (*p_c)[i];
      struct text_complex::access::prefix_line const& b_line = (*p_c)[i+1];
      reedkiln_assert(line.len <= b_line.len);
      reedkiln_assert(
          (line.code<<(15-line.len)) <= (b_line.code<<(15-b_line.len))
        );
    }
  }
  /* binary search */{
    std::size_t i;
    std::size_t len = p_c->size();
    for (i = 0u; i < len; ++i) {
      unsigned int n;
      unsigned int bits;
      size_t j;
      /* */{
        struct text_complex::access::prefix_line const& line = (*p_c)[i];
        n = line.len;
        bits = line.code;
      }
      if (n == 0)
        continue;
      j = text_complex::access::fixlist_codebsearch(*p_c, n, bits);
      reedkiln_assert(j == i);
    }
  }
  return Reedkiln_OK;
}

int test_fixlist_preset(void* data)
{
  text_complex::access::prefix_list* const p =
    static_cast<text_complex::access::prefix_list*>(data);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  text_complex::access::prefix_preset x =
    static_cast<text_complex::access::prefix_preset>(
          testfont_rand_int_range(0,7)
        );
  std::array<tca::prefix_line,2> dsp = {};
  /* generate once */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    text_complex::access::fixlist_preset(*p, x);
#else
    text_complex::access::api_error ae;
    text_complex::access::fixlist_preset(*p, x, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  }
  std::size_t sz = p->size();
  reedkiln_assert(sz > 0);
  std::size_t i = testfont_rand_size_range(0,sz-1);
  dsp[0] = (*p)[i];
  /* generate again */{
#if !(defined TextComplexAccessP_NO_EXCEPT)
    text_complex::access::fixlist_preset(*p, x);
#else
    text_complex::access::api_error ae;
    text_complex::access::fixlist_preset(*p, x, ae);
    reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
    reedkiln_assert(p->size() == sz);
  }
  dsp[1] = (*p)[i];
  reedkiln_assert(dsp[0].code == dsp[1].code);
  reedkiln_assert(dsp[0].len == dsp[1].len);
  reedkiln_assert(dsp[0].value == dsp[1].value);
  return Reedkiln_OK;
}


int test_fixlist_gen_lengths(void* data)
{
  text_complex::access::prefix_list* const p =
    static_cast<text_complex::access::prefix_list*>(data);
  text_complex::access::prefix_list const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  text_complex::access::prefix_histogram ph(p_c->size());
  /* extract the histogram */{
    std::size_t i;
    std::size_t sz = p_c->size();
    for (i = 0; i < sz; ++i) {
      ph[i] = (*p_c)[i].len;
    }
  }
#if !(defined TextComplexAccessP_NO_EXCEPT)
  text_complex::access::fixlist_gen_lengths(*p, ph, 15);
#else
  text_complex::access::api_error ae;
  text_complex::access::fixlist_gen_lengths(*p, ph, 15, ae);
  reedkiln_assert(ae == text_complex::access::api_error::Success);
#endif /*TextComplexAccessP_NO_EXCEPT*/
  /* inspect the new code lengths */{
    std::size_t const len = p->size();
    std::size_t nonzero_count = 0u;
    unsigned long int sum = 0u;
    reedkiln::cxx_log() << "total "<<len;
    for (std::size_t i = 0; i < len; ++i) {
      struct text_complex::access::prefix_line const& line = (*p)[i];
      reedkiln::cxx_log() << "; ["<<i<<"]={l"
        <<line.len<<" v "<<line.value<<"}";
      if (ph[i] > 0) {
        reedkiln_assert(line.len > 0u);
        reedkiln_assert(line.len <= 15u);
        sum += (32768u>>line.len);
        nonzero_count += 1u;
      } else {
        reedkiln_assert(line.len == 0u);
      }
    }
    if (nonzero_count == 0) {
      reedkiln_assert(sum == 0);
    } else if (nonzero_count == 1) {
      reedkiln_assert(sum == 16384);
    } else reedkiln_assert(sum == 32768);
  }
  return Reedkiln_OK;
}




int test_fixlist_hist_cycle(void* data)
{
  text_complex::access::prefix_histogram* ptr[2];
  (void)data;
  ptr[0] = text_complex::access::fixlist_histogram_new(288);
  ptr[1] = new text_complex::access::prefix_histogram(288);
  std::unique_ptr<text_complex::access::prefix_histogram> ptr2 =
      text_complex::access::fixlist_histogram_unique(288);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  text_complex::access::fixlist_histogram_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_fixlist_hist_setup(void* )
{
  return text_complex::access::fixlist_histogram_new(
        testfont_rand_size_range(4,256)
      );
}




void test_fixlist_hist_teardown(void* fixture) {
  text_complex::access::fixlist_histogram_destroy(
      static_cast<text_complex::access::prefix_histogram*>(fixture)
    );
  return;
}

int test_fixlist_hist_item(void* data)
{
  text_complex::access::prefix_histogram* const p =
    static_cast<text_complex::access::prefix_histogram*>(data);
  text_complex::access::prefix_histogram const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  text_complex::access::uint32 const* dsp[4];
  std::size_t sz = p->size();
  reedkiln_assert(sz >= 4);
  reedkiln_assert(sz <= 256);
  std::size_t i = testfont_rand_size_range(0,static_cast<int>(sz)-1);
  dsp[0] = &(*p)[i];
  dsp[1] = &(*p_c)[i];
  dsp[2] = &p->at(i);
  dsp[3] = &p_c->at(i);
  reedkiln_assert(dsp[0]);
  reedkiln_assert(dsp[0] == dsp[1]);
  reedkiln_assert(dsp[0] == dsp[2]);
  reedkiln_assert(dsp[0] == dsp[3]);
  return Reedkiln_OK;
}





int main(int argc, char **argv) {
  tcmplxAtest_arg args{};
  return testfont_do_main(tests_fixlist, &args, argc, argv);
}
