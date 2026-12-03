/**
 * @brief Test program for woff2
 */
#include "testfont.hpp"
#include "text-complex-plus/access/woff2.hpp"
#include "text-complex-plus/access/offtable.hpp"
#include "mmaptwo-plus/mmaptwo.hpp"
#include "reedkiln/log.h"
#include "reedkiln/reedkiln.h"
#include <array>
#include <string>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace tca = text_complex::access;

static int test_woff2_cycle_new(void* data);
static int test_woff2_cycle_stdnew(void* data);
static int test_woff2_cycle_unique(void* data);
static int test_woff2_item(void* data);
static int test_woff2_tag_toi(void* data);
static void* test_woff2_null_setup(void* user_data);
static void* test_woff2_setup(void* user_data);
static void test_woff2_teardown(void* fixture);


static reedkiln_box const box_woff2 = {
  test_woff2_setup,test_woff2_teardown
};

static reedkiln_entry const tests_woff2[] = {
  {"access/woff2/cycle/new", test_woff2_cycle_new },
  {"access/woff2/cycle/operator new", test_woff2_cycle_stdnew,
    0,reedkiln::expect_box<void,reedkiln::cxx_accept<tca::api_exception>>::ptr },
  {"access/woff2/cycle/unique", test_woff2_cycle_unique },
  {"access/woff2/item", test_woff2_item, 0,&box_woff2 },
  {"access/woff2/tag_toi", test_woff2_tag_toi },
  {nullptr}
};





int test_woff2_cycle_new(void* data)
{
  std::array<text_complex::access::woff2*,1> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::woff2_new(nullptr);
  reedkiln_assert(!ptr[0]);
  text_complex::access::woff2_destroy(ptr[0]);
  return Reedkiln_OK;
}
int test_woff2_cycle_stdnew(void* data)
{
  std::array<text_complex::access::woff2*,1> ptr = {};
  (void)data;
  ptr[0] = new text_complex::access::woff2(nullptr);
  reedkiln_assert(!ptr[0]);
  delete ptr[0];
  return Reedkiln_NOT_OK;
}
int test_woff2_cycle_unique(void* data)
{
  std::array<text_complex::access::woff2*,1> ptr = {};
  (void)data;
  std::unique_ptr<text_complex::access::woff2> ptr2 =
      text_complex::access::woff2_unique(nullptr);
  reedkiln_assert(!ptr2.get());
  return Reedkiln_OK;
}

void* test_woff2_null_setup(void* user_data)
{
  return text_complex::access::woff2_new(
      nullptr
    );
}

void* test_woff2_setup(void* user_data) {
  struct tcmplxAtest_arg& tfa =
    *static_cast<struct tcmplxAtest_arg *>(user_data);
  mmaptwo::mmaptwo_i *const m2i =
      (tfa.font_path.size() > 0)
    ? mmaptwo::open(tfa.font_path.c_str(), "re", 0,0)
    : tcmplxAtest_gen_maptwo
        ( tcmplxAtest_Zero, 256, reedkiln_rand() );
  text_complex::access::woff2* const w2 =
    text_complex::access::woff2_new(m2i);
  if (!w2) {
    delete m2i;
  }
  return w2;
}

void test_woff2_teardown(void* fixture) {
  text_complex::access::woff2_destroy(
      static_cast<struct text_complex::access::woff2*>(fixture)
    );
  return;
}

int test_woff2_item(void* data)
{
  text_complex::access::woff2* const p =
    static_cast<text_complex::access::woff2*>(data);
  text_complex::access::woff2 const* const p_c = p;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  /* inspect offset table items */{
    text_complex::access::offset_table const& offt =
      p_c->get_offsets();
    std::size_t const l = offt.size();
    std::size_t i;
    for (i = 0; i < l; ++i) {
      text_complex::access::offset_line const& line = offt[i];
      std::string tag(4,0);
      std::memcpy(&tag[0], line.tag, 4);
      reedkiln::cxx_log() << "["<<i<<"]={\""
        <<tag.c_str()<<"\", "<<line.length<<" @"<<line.offset<<"};";
    }
  }
  return Reedkiln_OK;
}
int test_woff2_tag_toi(void* data)
{
  (void)data;
  unsigned int i = static_cast<unsigned int>(reedkiln_rand()&63);
  if (i == 63) {
    unsigned char const* value = text_complex::access::woff2_tag_fromi(i);
    reedkiln_assert(!value);
    unsigned char buf[4] = {1,2,3,4};
    unsigned int j = text_complex::access::woff2_tag_toi(buf);
    reedkiln_assert(j == i);
  } else {
    unsigned char const* value = text_complex::access::woff2_tag_fromi(i);
    reedkiln_assert(value);
    std::array<unsigned char,4> buf = {};
    std::memcpy(buf.data(),value,buf.size());
    unsigned int j = text_complex::access::woff2_tag_toi(buf.data());
    reedkiln_assert(j == i);
  }
  return Reedkiln_OK;
}


int main(int argc, char **argv) {
  tcmplxAtest_arg tfa = {};
  return testfont_do_main(tests_woff2, &tfa, argc, argv);
}
