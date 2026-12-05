/**
 * @brief Test program for sequential
 */
#include "testfont.hpp"
#include "text-complex-plus/access/seq.hpp"
#include "mmaptwo-plus/mmaptwo.hpp"
#include "reedkiln/log.h"
#include "reedkiln/reedkiln.h"
#include <ios>
#include <vector>
#include <array>
#include <memory>
#include <locale>
#include <limits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstddef>

namespace tca = text_complex::access;

struct test_seq_fixture {
  text_complex::access::sequential* seq;
  mmaptwo::mmaptwo_i* mapper;
  int gen;
  unsigned int seed;
  std::size_t len;
};

static int test_seq_cycle(void* data);
static int test_seq_null_eof(void* data);
static int test_seq_eof(void* data);
static int test_seq_eof_const(void* data);
static int test_seq_seek(void* data);
static int test_seq_whence(void* data);
#if  (!(defined TextComplexAccessP_NO_IOSTREAM)) \
  && (!(defined TextComplexAccessP_NO_LOCALE))
static int test_seqbuf_cycle(void* data);
static int test_seqstream_cycle(void* data);
static int test_seqwbuf_cycle(void* data);
static int test_seqwstream_cycle(void* data);
static int test_seqstream_eof(void* data);
static int test_seqstream_eof_const(void* data);
static int test_seqstream_seek(void* data);
static int test_seqstream_whence(void* data);
static int test_seqstream_setbuf(void* data);
static int test_seqwstream_eof(void* data);
static int test_seqwstream_eof_const(void* data);
static int test_seqwstream_seek(void* data);
static int test_seqwstream_whence(void* data);
static int test_seqwstream_setbuf(void* data);
#endif //TextComplexAccessP_NO_IOSTREAM && TextComplexAccessP_NO_LOCALE

static void* test_seq_null_setup(void* user_data);
static void* test_seq_setup(void* user_data);
static void* test_seq_mapper_setup(void* user_data);
static void test_seq_teardown(void* fixture);


class WideCaster
{
private:
  using CodeCvt = std::codecvt<wchar_t,char,std::mbstate_t>;
  std::wstring prestore;
  std::size_t len = 0;
  std::size_t pos = 0;
  int gen = tcmplxAtest_Zero;
  unsigned seed = 1;
public:
  WideCaster(std::size_t len, int gen, unsigned seed) noexcept
    : len(len), gen(gen), seed(seed)
  {
    jump(0);
  }
  void hop(std::size_t start)
  {
    if (start >= pos && start - pos < prestore.size())
      return;
    jump(start);
  }
  void jump(std::size_t start)
  {
    if (start == std::numeric_limits<std::size_t>::max())
      return;
    auto& loc = std::locale::classic();
    if (!std::has_facet<CodeCvt>(loc))
    {
      do_noconv(len, gen, seed);
      return;
    }
    const CodeCvt& facet = std::use_facet<CodeCvt>(loc);
    if (facet.always_noconv())
    {
      do_noconv(len, gen, seed);
      return;
    }
    prestore.clear();
    pos = start;
    if (start >= len)
      return;
    std::string text;
    text.resize(len - start);
    for (std::size_t j = 0; j < text.size(); ++j)
      text[j] = static_cast<char>(tcmplxAtest_gen_datum(gen, j+start, seed));
    // Convert until it stops.
    std::mbstate_t mb = {};
    char const* data_ptr = text.data();
    char const* const data_end = text.data() + text.size();
    bool done = false;
    for (std::size_t i = 0; i < text.size(); ++i)
    {
      if (data_ptr >= data_end || done)
        break;
      std::array<wchar_t,1> sink = {};
      wchar_t* sink_ptr = sink.data();
      auto const result = facet.in(mb, data_ptr, data_end, data_ptr,
        sink.data(), sink.data()+sink.size(), sink_ptr);
      if (sink_ptr > sink.data())
        prestore.push_back(sink.front());
      done = (result != std::codecvt_base::partial);
    }
  }
  template <typename t>
  t index(std::size_t v) const noexcept
  {
    if (v < pos)
      return static_cast<t>(-1);
    std::size_t const local = v - pos;
    return local < prestore.size() ? static_cast<t>(prestore[local]) : static_cast<t>(-1);
  }
private:
  void do_noconv(std::size_t len, int gen, unsigned seed)
  {
    prestore.resize(len);
    for (std::size_t i = 0; i < prestore.size(); ++i)
      prestore[i] = static_cast<wchar_t>(tcmplxAtest_gen_datum(gen, i, seed));
    pos = 0;
  }
};



static reedkiln_box const box_seq_null = {
  test_seq_null_setup,test_seq_teardown
};
static reedkiln_box const box_seq = {
  test_seq_setup,test_seq_teardown
};
static reedkiln_box const box_seq_mapper = {
  test_seq_mapper_setup,test_seq_teardown
};

static reedkiln_entry const tests_seq[] = {
  {"access/seq/cycle", test_seq_cycle },
  {"access/seq/null_eof", test_seq_null_eof, 0, &box_seq_null },
  {"access/seq/eof", test_seq_eof, 0,&box_seq },
  {"access/seq/eof_const", test_seq_eof_const, 0,&box_seq },
  {"access/seq/seek", test_seq_seek, 0,&box_seq },
  {"access/seq/null_seek", test_seq_seek, 0,&box_seq_null },
  {"access/seq/whence", test_seq_whence, 0,&box_seq },
  {"access/seq/null_whence", test_seq_whence, 0,&box_seq_null },
#if  (!(defined TextComplexAccessP_NO_IOSTREAM)) \
  && (!(defined TextComplexAccessP_NO_LOCALE))
  {"access/seq/buf/cycle", test_seqbuf_cycle },
  {"access/seq/stream/cycle", test_seqstream_cycle },
  {"access/seq/wbuf/cycle", test_seqwbuf_cycle },
  {"access/seq/wstream/cycle", test_seqwstream_cycle },
  {"access/seq/stream/null_eof", test_seqstream_eof, 0,&box_seq_null },
  {"access/seq/stream/eof", test_seqstream_eof, 0,&box_seq_mapper },
  {"access/seq/stream/seek", test_seqstream_seek, 0,&box_seq_mapper },
  {"access/seq/stream/null_seek", test_seqstream_seek, 0,&box_seq_null },
  {"access/seq/stream/whence", test_seqstream_whence, 0,&box_seq_mapper },
  {"access/seq/stream/null_whence", test_seqstream_whence, 0,&box_seq_null },
  {"access/seq/stream/setbuf", test_seqstream_setbuf, 0,&box_seq_mapper },
  {"access/seq/wstream/null_eof", test_seqwstream_eof, 0,&box_seq_null },
  {"access/seq/wstream/eof", test_seqwstream_eof, 0,&box_seq_mapper },
  {"access/seq/wstream/seek", test_seqwstream_seek, 0,&box_seq_mapper },
  {"access/seq/wstream/null_seek", test_seqwstream_seek, 0,&box_seq_null },
  {"access/seq/wstream/whence", test_seqwstream_whence, 0,&box_seq_mapper },
  {"access/seq/wstream/null_whence", test_seqwstream_whence, 0,&box_seq_null },
  {"access/seq/wstream/setbuf", test_seqwstream_setbuf, 0, &box_seq_mapper },
#endif //TextComplexAccessP_NO_IOSTREAM && TextComplexAccessP_NO_LOCALE
  {nullptr}
};





int test_seq_cycle(void* data)
{
  std::array<tca::sequential*,2> ptr = {};
  (void)data;
  ptr[0] = text_complex::access::seq_new(nullptr);
  ptr[1] = new text_complex::access::sequential(nullptr);
  std::unique_ptr<text_complex::access::sequential> ptr2 =
      text_complex::access::seq_unique(nullptr);
  reedkiln_assert(ptr[0]);
  reedkiln_assert(ptr[1]);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr[0] != ptr[1]);
  reedkiln_assert(ptr[0] != ptr2.get());
  text_complex::access::seq_destroy(ptr[0]);
  delete ptr[1];
  return Reedkiln_OK;
}

void* test_seq_null_setup(void* user_data) {
  test_seq_fixture* fixt = new test_seq_fixture{};
  fixt->seq = text_complex::access::seq_new(nullptr);
  fixt->mapper = nullptr;
  fixt->len = 0u;
  fixt->gen = -1;
  return fixt;
}

void* test_seq_setup(void* user_data) {
  test_seq_fixture* fixt = new test_seq_fixture{};
  fixt->gen = testfont_rand_int_range(0,tcmplxAtest_MAX);
  fixt->len = testfont_rand_size_range(0,32767);
  if (fixt->len > tcmplxAtest_gen_size(fixt->gen))
    fixt->len = tcmplxAtest_gen_size(fixt->gen);
  fixt->seed = reedkiln_rand();
  fixt->mapper = tcmplxAtest_gen_maptwo(fixt->gen, fixt->len, fixt->seed);
  if (fixt->mapper) {
    fixt->seq = text_complex::access::seq_new(fixt->mapper);
  } else fixt->seq = nullptr;
  return fixt;
}

void* test_seq_mapper_setup(void* user_data)
{
  test_seq_fixture* fixt = new test_seq_fixture{};
  fixt->gen = testfont_rand_int_range(0,tcmplxAtest_MAX);
  fixt->len = testfont_rand_size_range(0,32767);
  if (fixt->len > tcmplxAtest_gen_size(fixt->gen))
    fixt->len = tcmplxAtest_gen_size(fixt->gen);
  fixt->seed = reedkiln_rand();
  fixt->mapper = tcmplxAtest_gen_maptwo(fixt->gen, fixt->len, fixt->seed);
  fixt->seq = nullptr;
  return fixt;
}


void test_seq_teardown(void* fixture) {
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(fixture);
  text_complex::access::seq_destroy(fixt->seq);
  if (fixt->mapper)
    delete fixt->mapper;
  delete fixt;
  return;
}




int test_seq_null_eof(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  text_complex::access::sequential* const p = fixt->seq;
  text_complex::access::sequential const* const p_c = p;
  bool use_const = (testfont_rand_int_range(0,1) != 0);
  if (p == nullptr)
    return Reedkiln_IGNORE;
  if (use_const) {
    reedkiln_assert(p_c->get_pos() == 0u);
  } else {
    reedkiln_assert(p->get_pos() == 0u);
  }
  reedkiln_assert(p->get_byte() == -1);
  if (use_const) {
    reedkiln_assert(p_c->get_pos() == 0u);
  } else {
    reedkiln_assert(p->get_pos() == 0u);
  }
  return Reedkiln_OK;
}

int test_seq_eof(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  text_complex::access::sequential* const p = fixt->seq;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  reedkiln::cxx_log() << "inspecting until "<<fixt->len<<"; ";
  if (fixt->len > 0u) {
    size_t i;
    for (i = 0u; i < fixt->len; ++i) {
      int b;
      int const d = tcmplxAtest_gen_datum(fixt->gen, i, fixt->seed);
      reedkiln_assert(p->get_pos() == i);
      b = p->get_byte();
      if (b!=d)
        reedkiln::cxx_log() << "breaks at "<<i<<"; ";
      reedkiln_assert(b == d);
    }
    reedkiln_assert(p->get_pos() == i);
    reedkiln_assert(p->get_byte() == -1);
  } else {
    reedkiln_assert(p->get_pos() == 0u);
    reedkiln_assert(p->get_byte() == -1);
    reedkiln_assert(p->get_pos() == 0u);
  }
  return Reedkiln_OK;
}


int test_seq_eof_const(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  text_complex::access::sequential* const p = fixt->seq;
  text_complex::access::sequential const* const p_c = fixt->seq;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  reedkiln::cxx_log() << "inspecting until "<<fixt->len<<"; ";
  if (fixt->len > 0u) {
    size_t i;
    for (i = 0u; i < fixt->len; ++i) {
      int b;
      int const d = tcmplxAtest_gen_datum(fixt->gen, i, fixt->seed);
      reedkiln_assert(p_c->get_pos() == i);
      b = p->get_byte();
      if (b!=d)
        reedkiln::cxx_log() << "breaks at "<<i<<"; ";
      reedkiln_assert(b == d);
    }
    reedkiln_assert(p_c->get_pos() == i);
    reedkiln_assert(p->get_byte() == -1);
  } else {
    reedkiln_assert(p_c->get_pos() == 0u);
    reedkiln_assert(p->get_byte() == -1);
    reedkiln_assert(p_c->get_pos() == 0u);
  }
  return Reedkiln_OK;
}

int test_seq_seek(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  text_complex::access::sequential* const p = fixt->seq;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  reedkiln::cxx_log() << "inspecting until "<<fixt->len<<"; ";
  /* */{
    for (int j = 0; j < 20; ++j) {
      std::size_t i;
      if (j == 0u)
        i = fixt->len;
      else if (j == 1u)
        i = fixt->len-1u;
      else if (j == 19)
        i = 0u;
      else
        i = testfont_rand_size_range(0, 32767);
      if (i > fixt->len) {
        /* expect failure */
        std::size_t res = p->set_pos(i);
        if (res != ~(std::size_t)0u)
          reedkiln::cxx_log() << "breaks past " << i;
        reedkiln_assert(~static_cast<std::size_t>(0u) == res);
      } else if (i == fixt->len) {
        int b;
        int const d = -1;
        reedkiln_assert(i == p->set_pos(i));
        b = p->get_byte();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at the end ("<<i<<")";
        reedkiln_assert(b == d);
      } else {
        /* expect success */
        int b;
        int const d = tcmplxAtest_gen_datum(fixt->gen, i, fixt->seed);
        reedkiln_assert(i == p->set_pos(i));
        b = p->get_byte();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at " << i;
        reedkiln_assert(b == d);
      }
    }
  }
  return Reedkiln_OK;
}

int test_seq_whence(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  text_complex::access::sequential* const p = fixt->seq;
  if (p == nullptr)
    return Reedkiln_IGNORE;
  reedkiln::cxx_log() << "inspecting until " << fixt->len << "; ";
  /* */{
    std::size_t i = 0u;
    std::size_t const fail = ~(std::size_t)0u;
    for (int j = 0; j < 20; ++j) {
      long int const dist = testfont_rand_int_range(-32767, 32767);
      text_complex::access::seq_whence whence =
        static_cast<text_complex::access::seq_whence>(
            testfont_rand_int_range(0,2)
          );
      std::size_t landing_i;
      /* predict where the read position should land */
      switch (whence) {
      case text_complex::access::seq_whence::Set:
        landing_i = (dist < 0) ? fail : static_cast<std::size_t>(dist);
        break;
      case text_complex::access::seq_whence::Cur:
        if (dist < 0) {
          std::size_t pdist = static_cast<std::size_t>(-dist);
          landing_i = (pdist > i) ? fail : i-pdist;
        } else {
          std::size_t pdist = static_cast<std::size_t>(dist);
          landing_i = (pdist > fixt->len-i) ? fail : i+pdist;
        }
        break;
      case text_complex::access::seq_whence::End:
        if (dist > 0)
          landing_i = fail;
        else {
          std::size_t pdist = static_cast<std::size_t>(-dist);
          landing_i = (pdist > fixt->len) ? fail : fixt->len-pdist;
        }
        break;
      }
      if (landing_i > fixt->len) {
        /* expect failure */
        long int res = p->seek(dist, whence);
        if (res >= -1L)
          reedkiln::cxx_log() << "breaks past " << i
            << " to " << landing_i << " (" << dist << "," << static_cast<int>(whence) << ")";
        reedkiln_assert(res < -1L);
      } else if (landing_i == fixt->len) {
        int b;
        int const d = -1;
        long int res = p->seek(dist,whence);
        if (res != static_cast<long int>(landing_i))
          reedkiln::cxx_log() << "breaks from "<<i<<" to "<<landing_i
            <<" ("<<dist<<","<<static_cast<int>(whence)<<")";
        reedkiln_assert(static_cast<long int>(landing_i) == res);
        i = landing_i;
        b = p->get_byte();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at the end (" << i << ")";
        reedkiln_assert(b == d);
      } else {
        /* expect success */
        int b;
        int const d = tcmplxAtest_gen_datum(fixt->gen, landing_i, fixt->seed);
        long int res = p->seek(dist,whence);
        if (res != static_cast<long int>(landing_i))
          reedkiln::cxx_log() << "breaks from "<<i<<" to "<<landing_i
            << " ("<<dist<<","<<static_cast<int>(whence)<<")";
        reedkiln_assert(static_cast<long int>(landing_i) == res);
        i = landing_i;
        b = p->get_byte();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at " << i;
        reedkiln_assert(b == d);
        i += 1u;
      }
    }
  }
  return Reedkiln_OK;
}


#if  (!(defined TextComplexAccessP_NO_IOSTREAM)) \
  && (!(defined TextComplexAccessP_NO_LOCALE))
int test_seqbuf_cycle(void* data)
{
  text_complex::access::sequentialbuf v;
  text_complex::access::sequentialbuf* ptr;
  (void)data;
  ptr = new text_complex::access::sequentialbuf;
  std::unique_ptr<text_complex::access::sequentialbuf> ptr2 (
        new text_complex::access::sequentialbuf
      );
  reedkiln_assert(ptr);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr != &v);
  reedkiln_assert(ptr != ptr2.get());
  /* swap test */{
    text_complex::access::sequentialbuf w;
    w.swap(v);
    w.swap(*ptr);
    w.swap(*ptr2.get());
  }
  /* move test */{
    text_complex::access::sequentialbuf w = std::move(v);
    v = std::move(w);
  }
  delete ptr;
  return Reedkiln_OK;
}

int test_seqwbuf_cycle(void* data)
{
  text_complex::access::wsequentialbuf v;
  text_complex::access::wsequentialbuf* ptr;
  (void)data;
  ptr = new text_complex::access::wsequentialbuf();
  std::unique_ptr<text_complex::access::wsequentialbuf> ptr2 (
        new text_complex::access::wsequentialbuf
      );
  reedkiln_assert(ptr);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr != &v);
  reedkiln_assert(ptr != ptr2.get());
  /* swap test */{
    text_complex::access::wsequentialbuf w;
    w.swap(v);
    w.swap(*ptr);
    w.swap(*ptr2.get());
  }
  /* move test */{
    text_complex::access::wsequentialbuf w = std::move(v);
    v = std::move(w);
  }
  delete ptr;
  return Reedkiln_OK;
}

int test_seqstream_cycle(void* data)
{
  text_complex::access::isequentialstream v;
  text_complex::access::isequentialstream* ptr;
  (void)data;
  ptr = new text_complex::access::isequentialstream;
  std::unique_ptr<text_complex::access::isequentialstream> ptr2 (
      new text_complex::access::isequentialstream
    );
  reedkiln_assert(ptr);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr != ptr2.get());
  reedkiln_assert(ptr != &v);
  /* swap test */{
    text_complex::access::isequentialstream w;
    w.swap(v);
    w.swap(*ptr);
    w.swap(*ptr2.get());
  }
  /* move test */{
    text_complex::access::isequentialstream w = std::move(v);
    v = std::move(w);
  }
  delete ptr;
  return Reedkiln_OK;
}

int test_seqwstream_cycle(void* data)
{
  text_complex::access::wisequentialstream v;
  text_complex::access::wisequentialstream* ptr;
  (void)data;
  ptr = new text_complex::access::wisequentialstream;
  std::unique_ptr<text_complex::access::wisequentialstream> ptr2 (
      new text_complex::access::wisequentialstream
    );
  reedkiln_assert(ptr);
  reedkiln_assert(ptr2.get());
  reedkiln_assert(ptr != ptr2.get());
  reedkiln_assert(ptr != &v);
  /* swap test */{
    text_complex::access::wisequentialstream w;
    w.swap(v);
    w.swap(*ptr);
    w.swap(*ptr2.get());
  }
  /* move test */{
    text_complex::access::wisequentialstream w = std::move(v);
    v = std::move(w);
  }
  delete ptr;
  return Reedkiln_OK;
}

int test_seqstream_eof(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::isequentialstream v(m);
  /* TODO randomly test
   * ...sequential_buf<...>::pubsetbuf(char*, std::streamsize) */
  reedkiln::cxx_log() << "inspecting until "<<fixt->len<<"; ";
  /* */{
    size_t i;
    char pre_b;
    for (i = 0u; i < fixt->len; ++i) {
      int b;
      int const d = tcmplxAtest_gen_datum(fixt->gen, i, fixt->seed);
      reedkiln_assert(v.tellg() == i);
      if (!v.get(pre_b)) {
        b = -1;
      } else {
        b = ((unsigned char)pre_b)&255;
      }
      if (b!=d)
        reedkiln::cxx_log() << "breaks at "<<i;
      reedkiln_assert(b == d);
      if (b == -1) {
        return /*early*/ Reedkiln_OK;
      }
    }
    reedkiln_assert(v.tellg() == i);
    reedkiln_assert(!v.get(pre_b));
    reedkiln_assert(v.eof());
    reedkiln_assert(v.tellg() == -1);
  }
  return Reedkiln_OK;
}

int test_seqstream_seek(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::isequentialstream v(m);
  reedkiln::cxx_log() << "inspecting until "<<fixt->len << "; ";
  /* */{
    for (int j = 0; j < 20; ++j) {
      std::size_t i;
      if (j == 0u)
        i = fixt->len;
      else if (j == 1u)
        i = fixt->len-1u;
      else if (j == 19)
        i = 0u;
      else
        i = testfont_rand_size_range(0, 32767);
      v.clear();
      if (i > fixt->len) {
        /* expect failure */
        v.seekg(i);
        if (!v.fail())
          reedkiln::cxx_log() << "breaks past "<<i;
        reedkiln_assert(!static_cast<bool>(v));
      } else if (i == fixt->len) {
        int b;
        int const d = -1;
        v.seekg(i);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails at the end ("<<i<<")";
        reedkiln_assert(i == v.tellg());
        reedkiln_assert(bool_v);
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at the end ("<<i<<")";
        reedkiln_assert(b == d);
      } else {
        /* expect success */
        int b;
        int const d = tcmplxAtest_gen_datum(fixt->gen, i, fixt->seed);
        v.seekg(i);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails at "<<i;;
        reedkiln_assert(i == v.tellg());
        reedkiln_assert(bool_v);
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at "<<i;
        reedkiln_assert(b == d);
      }
    }
  }
  return Reedkiln_OK;
}

int test_seqstream_whence(void* data)
{
  /* test with 0x1227ce1f */
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::isequentialstream v(m);
  reedkiln::cxx_log() << "inspecting until "<<fixt->len<<"; ";
  /* */{
    std::size_t i = 0u;
    std::size_t const fail = ~(std::size_t)0u;
    for (int j = 0; j < 20; ++j) {
      long int const dist = testfont_rand_int_range(-32767, 32767);
      std::ios_base::seekdir dir;
      std::size_t landing_i;
      int const rir = testfont_rand_int_range(0,2);
      v.clear();
      /* predict where the read position should land */
      switch (rir) {
      case 0:
        dir = std::ios_base::beg;
        landing_i = (dist < 0) ? fail : static_cast<std::size_t>(dist);
        break;
      case 1:
        dir = std::ios_base::cur;
        if (dist < 0) {
          std::size_t pdist = static_cast<std::size_t>(-dist);
          landing_i = (pdist > i) ? fail : i-pdist;
        } else {
          std::size_t pdist = static_cast<std::size_t>(dist);
          landing_i = (pdist > fixt->len-i) ? fail : i+pdist;
        }
        break;
      default:
        dir = std::ios_base::end;
        if (dist > 0)
          landing_i = fail;
        else {
          std::size_t pdist = static_cast<std::size_t>(-dist);
          landing_i = (pdist > fixt->len) ? fail : fixt->len-pdist;
        }
        break;
      }
      if (landing_i > fixt->len) {
        /* expect failure */
        v.seekg(dist, dir);
        if (!v.fail())
          reedkiln::cxx_log() << "breaks past "<<i<<" to "
            << landing_i << " ("<<dist<<","<<rir<<")";
        reedkiln_assert(!static_cast<bool>(v));
      } else if (landing_i == fixt->len) {
        int b;
        int const d = -1;
        v.seekg(dist,dir);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails from "<<i<<" to "
            << landing_i << " ("<<dist<<","<<rir<<")";
        reedkiln_assert(landing_i == v.tellg());
        reedkiln_assert(bool_v);
        i = landing_i;
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at the end ("<<i<<")";
        reedkiln_assert(b == d);
      } else {
        /* expect success */
        int b;
        int const d = tcmplxAtest_gen_datum(fixt->gen, landing_i, fixt->seed);
        v.seekg(dist,dir);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails from "<<i<<" to "
            << landing_i<<" ("<<dist<<","<<rir<<")";
        reedkiln_assert(landing_i == v.tellg());
        reedkiln_assert(bool_v);
        i = landing_i;
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at "<<i;
        reedkiln_assert(b == d);
        i += 1u;
      }
    }
  }
  return Reedkiln_OK;
}

int test_seqstream_setbuf(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::isequentialstream v(m);
  std::streamsize const buff_size = testfont_rand_int_range(1, 8192);
  std::vector<char> buff(static_cast<std::size_t>(buff_size));
  v.rdbuf()->pubsetbuf(buff.data(), static_cast<std::size_t>(buff_size));
  reedkiln::cxx_log() << "inspecting until " << fixt->len << "; ";
  /* */{
    std::size_t tell_next = testfont_rand_size_range(0,fixt->len);
    std::size_t seek_next = testfont_rand_size_range(0,fixt->len);
    bool seek_check = true;
    std::size_t buff_point = 0u;
    size_t i;
    char pre_b;
    std::fpos<std::mbstate_t> seek_pos = std::fpos<std::mbstate_t>(-1);
    for (i = 0u; i < fixt->len; ++i) {
      if (seek_check) {
        if (tell_next == i) {
          seek_pos = v.tellg();
        }
        if (seek_next == i) {
          if (seek_pos == std::fpos<std::mbstate_t>(-1)) {
            /* relative seek */
            v.seekg(static_cast<int>(tell_next), std::ios_base::beg);
            if (tell_next == fixt->len)
              break;
            else i = tell_next;
          } else {
            v.seekg(seek_pos);
            i = tell_next;
          }
          buff_point = 0u;
          seek_check = false;
        }
      }
      int b;
      int const d = tcmplxAtest_gen_datum(fixt->gen, i, fixt->seed);
      reedkiln_assert(v.tellg() == i);
      if (!v.get(pre_b)) {
        b = -1;
      } else {
        b = ((unsigned char)pre_b)&255;
      }
      if (b!=d)
        reedkiln::cxx_log() << "breaks at "<<i;
      reedkiln_assert(b == d);
      if (b == -1) {
        return /*early*/ Reedkiln_OK;
      } else {
        reedkiln_assert(d == (buff[buff_point]&255u));
        buff_point = (buff_point+1)%buff_size;
      }
    }
    reedkiln_assert(v.tellg() == i);
    reedkiln_assert(!v.get(pre_b));
    reedkiln_assert(v.eof());
    reedkiln_assert(v.tellg() == -1);
  }
  return Reedkiln_OK;
}

int test_seqwstream_eof(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::wisequentialstream v(m);
  /* TODO randomly test
   * ...sequential_buf<...>::pubsetbuf(wchar_t*, std::streamsize) */
  v.imbue(std::locale::classic());
  reedkiln::cxx_log() << "inspecting until " << fixt->len << "; ";
  WideCaster caster(fixt->len, fixt->gen, fixt->seed);
  /* */{
    size_t i;
    wchar_t pre_b;
    for (i = 0u; i < fixt->len; ++i) {
      std::wint_t b;
      std::wint_t const d = caster.index<std::wint_t>(i);
      reedkiln_assert(v.tellg() == i);
      if (!v.get(pre_b)) {
        b = -1;
      } else {
        if (pre_b > 255)
          b = 256;
        else
          b = ((unsigned char)pre_b)&255;
      }
      if (b!=d)
        reedkiln::cxx_log() << "breaks at " << i;
      reedkiln_assert(b == d);
      if (b == -1) {
        return /*early*/ Reedkiln_OK;
      }
    }
    reedkiln_assert(v.tellg() == i);
    reedkiln_assert(!v.get(pre_b));
    reedkiln_assert(v.eof());
    reedkiln_assert(v.tellg() == -1);
  }
  return Reedkiln_OK;
}

int test_seqwstream_seek(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::wisequentialstream v(m);
  v.imbue(std::locale::classic());
  reedkiln::cxx_log() << "inspecting until " << fixt->len << "; ";
  WideCaster caster(fixt->len, fixt->gen, fixt->seed);
  /* */{
    for (int j = 0; j < 20; ++j) {
      std::size_t i;
      if (j == 0u)
        i = fixt->len;
      else if (j == 1u)
        i = fixt->len-1u;
      else if (j == 19)
        i = 0u;
      else
        i = testfont_rand_size_range(0, 32767);
      caster.jump(i);
      v.clear();
      if (i > fixt->len) {
        /* expect failure */
        v.seekg(i);
        if (!v.fail())
          reedkiln::cxx_log() << "breaks past " << i;
        reedkiln_assert(!static_cast<bool>(v));
      } else if (i == fixt->len) {
        std::wint_t b;
        std::wint_t const d = -1;
        v.seekg(i);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails at the end (" << i << ")";
        reedkiln_assert(i == v.tellg());
        reedkiln_assert(bool_v);
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at the end ("<<i<<")";
        reedkiln_assert(b == d);
      } else {
        /* expect success (sort of) */
        std::wint_t b;
        std::wint_t const d = caster.index<std::wint_t>(i);
        v.seekg(i);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails at "<<i;
        reedkiln_assert(i == v.tellg());
        reedkiln_assert(bool_v);
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at "<<i;
        reedkiln_assert(b == d);
      }
    }
  }
  return Reedkiln_OK;
}

int test_seqwstream_whence(void* data)
{
  /* test with 0x1227ce1f */
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  if (fixt->len == 32528) {
    reedkiln::cxx_log() << "edge case: ";
  }
  text_complex::access::wisequentialstream v(m);
  reedkiln::cxx_log() << "inspecting until "<< fixt->len << "; ";
  WideCaster caster(fixt->len, fixt->gen, fixt->seed);
  /* */{
    int j;
    std::size_t i = 0u;
    std::size_t const fail = ~(std::size_t)0u;
    for (j = 0; j < 20; ++j) {
      long int const dist = testfont_rand_int_range(-32767, 32767);
      std::ios_base::seekdir dir;
      std::size_t landing_i;
      int const rir = testfont_rand_int_range(0,2);
      v.clear();
      /* predict where the read position should land */
      switch (rir) {
      case 0:
        dir = std::ios_base::beg;
        landing_i = (dist < 0) ? fail : static_cast<std::size_t>(dist);
        caster.jump(landing_i);
        break;
      case 1:
        dir = std::ios_base::cur;
        if (dist < 0) {
          std::size_t pdist = static_cast<std::size_t>(-dist);
          landing_i = (pdist > i) ? fail : i-pdist;
          caster.jump(landing_i);
        } else {
          std::size_t pdist = static_cast<std::size_t>(dist);
          landing_i = (pdist > fixt->len-i) ? fail : i+pdist;
          caster.hop(landing_i);
        }
        break;
      default:
        dir = std::ios_base::end;
        if (dist > 0)
          landing_i = fail;
        else {
          std::size_t pdist = static_cast<std::size_t>(-dist);
          landing_i = (pdist > fixt->len) ? fail : fixt->len-pdist;
        }
        caster.jump(landing_i);
        break;
      }
      reedkiln::cxx_log() << "whence "<<j<<" ("<<dist<<","<<rir<<") -> "<<landing_i<<"; ";
      if (landing_i > fixt->len) {
        /* expect failure */
        v.seekg(dist, dir);
        if (!v.fail())
          reedkiln::cxx_log() << "breaks past "<<i<<" to "
            <<landing_i << " ("<<dist<<","<<rir<<")";
        reedkiln_assert(!static_cast<bool>(v));
      } else if (landing_i == fixt->len) {
        std::wint_t b;
        std::wint_t const d = -1;
        v.seekg(dist,dir);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails from "<<i<<" to "<<landing_i
            <<" ("<<dist<<","<<rir<<")";
        reedkiln_assert(landing_i == v.tellg());
        reedkiln_assert(bool_v);
        i = landing_i;
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at the end (" << i<<")";
        reedkiln_assert(b == d);
      } else {
        /* expect success (sort of) */
        std::wint_t b;
        std::wint_t const d = caster.index<std::wint_t>(landing_i);
        v.seekg(dist,dir);
        bool const bool_v = static_cast<bool>(v);
        if (!bool_v)
          reedkiln::cxx_log() << "fails from "<<i<<" to "<<landing_i
            <<" ("<<dist<<","<<rir<<"); ";
        long long int tellg_res = v.tellg();
        if (landing_i != tellg_res)
          reedkiln::cxx_log() << "bad landing from "<<i<<" to "<<landing_i
            <<" ("<<dist<<","<<rir<<")";
        reedkiln_assert(landing_i == tellg_res);
        reedkiln_assert(bool_v);
        i = landing_i;
        b = v.get();
        if (b!=d)
          reedkiln::cxx_log() << "breaks at "<< i;
        reedkiln_assert(b == d);
        if (d != -1)
          i += 1u;
      }
    }
  }
  return Reedkiln_OK;
}


int test_seqwstream_setbuf(void* data)
{
  struct test_seq_fixture* const fixt =
    static_cast<struct test_seq_fixture*>(data);
  mmaptwo::mmaptwo_i* const m = fixt->mapper;
  text_complex::access::wisequentialstream v(m);
  std::streamsize const buff_size = testfont_rand_int_range(1, 8192);
  std::vector<wchar_t> buff(static_cast<std::size_t>(buff_size));
  v.rdbuf()->pubsetbuf(buff.data(), static_cast<std::size_t>(buff_size));
  reedkiln::cxx_log() << "inspecting until " << fixt->len;
  WideCaster caster(fixt->len, fixt->gen, fixt->seed);
  /* */{
    std::size_t tell_next = testfont_rand_size_range(0,fixt->len);
    std::size_t seek_next = testfont_rand_size_range(0,fixt->len);
    bool seek_check = true;
    std::size_t buff_point = 0u;
    size_t i;
    wchar_t pre_b;
    std::fpos<std::mbstate_t> seek_pos = std::fpos<std::mbstate_t>(-1);
    for (i = 0u; i < fixt->len; ++i) {
      if (seek_check) {
        if (tell_next == i) {
          seek_pos = v.tellg();
        }
        if (seek_next == i) {
          if (seek_pos == std::fpos<std::mbstate_t>(-1)) {
            /* relative seek */
            v.seekg(static_cast<int>(tell_next), std::ios_base::beg);
            if (tell_next == fixt->len)
              break;
            else i = tell_next;
          } else {
            v.seekg(seek_pos);
            i = tell_next;
          }
          buff_point = 0u;
          seek_check = false;
        }
      }
      std::wint_t b;
      std::wint_t const d = caster.index<std::wint_t>(i);
      reedkiln_assert(v.tellg() == i);
      if (!v.get(pre_b)) {
        b = -1;
      } else {
        if (pre_b > 255)
          b = 256;
        else
          b = ((unsigned char)pre_b)&255;
      }
      if (b!=d)
        reedkiln::cxx_log() << "breaks at " << i;
      reedkiln_assert(b == d);
      if (b == -1) {
        return /*early*/ Reedkiln_OK;
      } else {
        reedkiln_assert(d == (buff[buff_point]&255u));
        buff_point = (buff_point+1)%buff_size;
      }
    }
    reedkiln_assert(v.tellg() == i);
    reedkiln_assert(!v.get(pre_b));
    reedkiln_assert(v.eof());
    reedkiln_assert(v.tellg() == -1);
  }
  return Reedkiln_OK;
}

#endif //TextComplexAccessP_NO_IOSTREAM && TextComplexAccessP_NO_LOCALE


int main(int argc, char **argv) {
  return reedkiln_main(tests_seq, argc, argv, nullptr);
}
