/**
 * @file tests/testfont.hpp
 * @brief Test fonts.
 */
#include "testfont.hpp"
#include "text-complex-plus/access/api.hpp"
#include "mmaptwo-plus/mmaptwo.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <stdexcept>
#include <new>
#include <limits>
#include <climits>
#include <cerrno>
#include <cstdio>
#include <cstring>


static bool tcmplxAtest_arg_fp_parse(tcmplxAtest_arg*, int* arg, int argc,char** argv);
static bool tcmplxAtest_arg_prefixes_parse(tcmplxAtest_arg*,int*,int,char**);
static bool tcmplxAtest_arg_frequencies_parse(tcmplxAtest_arg*,int*,int,char**);
static bool tcmplxAtest_arg_ndirect_parse(tcmplxAtest_arg*,int*,int,char**);
static bool tcmplxAtest_arg_npostfix_parse(tcmplxAtest_arg*,int*,int,char**);


static bool tcmplxAtest_arg_parse_etc(std::string& sink, char const* key,
  int& argi, int argc, char** argv);

struct tcmplxAtest_argLine
{
  char const* name;
  bool (*parse)(tcmplxAtest_arg*, int*, int, char**);
};

static std::array<tcmplxAtest_argLine,5> const tcmplxAtest_arglist = {{
  { "font-path", tcmplxAtest_arg_fp_parse },
  { "prefixes", tcmplxAtest_arg_prefixes_parse },
  { "frequencies", tcmplxAtest_arg_frequencies_parse },
  { "ndirect", tcmplxAtest_arg_ndirect_parse },
  { "npostfix", tcmplxAtest_arg_npostfix_parse },
}};



std::string munit_plus_formatter<
    text_complex::access::api_error
  >::format(text_complex::access::api_error const& ae)
{
  char const* s = api_error_toa(ae);
  return s ? s : "Unknown";
}



class tcmplxAtest_mmtp : public mmaptwo::page_i {
public:
  std::size_t const len;
  std::size_t const off;
  unsigned char* const data;
  
public:
  tcmplxAtest_mmtp(std::size_t l, std::size_t o, unsigned char* d)
    : len(l), off(o), data(d)
  {
  }
  ~tcmplxAtest_mmtp(void) {
    delete[] data;
  }
  void* get(void) noexcept { return data; }
  void const* get(void) const noexcept { return data; }
  std::size_t length(void) const noexcept { return len; }
  std::size_t offset(void) const noexcept { return off; }
};
class tcmplxAtest_mmt : public mmaptwo::mmaptwo_i {
public:
  std::size_t const len;
  int const gen;
  unsigned int const seed;

public:
  tcmplxAtest_mmt(std::size_t l, int g, unsigned int s)
    : len(
        (l>tcmplxAtest_gen_size(g) ? tcmplxAtest_gen_size(g) : l)
      ), gen(g), seed(s)
  {
  }
  mmaptwo::page_i* acquire(std::size_t siz, std::size_t off) noexcept {
    if (off >= len
    ||  siz > (len-off))
    {
      /*throw std::out_of_range("tcmplxAtest_mmt::acquire");*/
      mmaptwo::set_errno(EDOM);
      return nullptr;
    } else {
      size_t i;
      unsigned char* data = new unsigned char[siz];
      for (i = 0; i < siz; ++i) {
        data[i] = (unsigned char)tcmplxAtest_gen_datum(gen, i+off, seed);
      }
      try {
        tcmplxAtest_mmtp* const out =
          new tcmplxAtest_mmtp(siz,off,data);
        return out;
      } catch (std::bad_alloc const& ) {
        delete[] data;
#if (defined ENOMEM)
        mmaptwo::set_errno(ENOMEM);
#else
        mmaptwo::set_errno(ERANGE);
#endif /*ENOMEM*/
        return nullptr;
      }
    }
    return nullptr;
  }
  size_t length(void) const noexcept {
    return len;
  }
  size_t offset(void) const noexcept {
    return 0u;
  }
};

static
int testfont_clamp_size(std::size_t z);
static
int testfont_clamp_uint(unsigned int z);


int tcmplxAtest_gen_datum(int n, size_t i, unsigned int seed) {
  switch (n) {
  case tcmplxAtest_Zero:
    return 0u;
  case tcmplxAtest_Ascending:
    return (unsigned char)((i+seed)&255u);
  case tcmplxAtest_Descending:
    return (unsigned char)(255u-((i+seed)&255u));
  case tcmplxAtest_Pseudorandom:
    {
      unsigned int const addend = (seed&255u);
      unsigned int const factor = ((seed>>8)&255u);
      unsigned int const count = (unsigned int)(i&511u);
      unsigned int i;
#if UINT_MAX <= 65535u
      unsigned int x = 0u;
#else
      unsigned int x = seed>>16u;
#endif /*UINT_MAX*/
      for (i = 0; i < count; ++i) {
        x = (x*factor)+addend;
      }
      return (unsigned char)(x&255);
    }
  default:
    return -1;
  }
}

std::size_t tcmplxAtest_gen_size(int n) {
  switch (n) {
  case tcmplxAtest_Zero:
  case tcmplxAtest_Ascending:
  case tcmplxAtest_Descending:
  case tcmplxAtest_Pseudorandom:
    return ~(std::size_t)0u;
  default:
    return 0u;
  }
}

mmaptwo::mmaptwo_i* tcmplxAtest_gen_maptwo
    (int n, size_t maxsize, unsigned int seed)
{
  return new tcmplxAtest_mmt(maxsize,n,seed);
}

int testfont_rand_int_range(int a, int b) {
  if (a == b)
    return a;
  else return (int)(reedkiln_rand() % (unsigned)(b-a)) + a;
}

int testfont_clamp_size(std::size_t z) {
  if (z > static_cast<unsigned int>(std::numeric_limits<int>::max())) {
    return std::numeric_limits<int>::max();
  } else return static_cast<int>(z);
}

std::size_t testfont_rand_size_range(std::size_t a, std::size_t b) {
  if (a == b)
    return a;
  else return testfont_rand_int_range(
      testfont_clamp_size(a), testfont_clamp_size(b)
    );
}

int testfont_clamp_uint(unsigned int z) {
  if (z > static_cast<unsigned int>(std::numeric_limits<int>::max())) {
    return std::numeric_limits<int>::max();
  } else return static_cast<int>(z);
}

unsigned int testfont_rand_uint_range(unsigned int a, unsigned int b) {
  if (a == b)
    return a;
  else return testfont_rand_int_range(
      testfont_clamp_uint(a), testfont_clamp_uint(b)
    );
}



static bool tcmplxAtest_arg_parse_etc(std::string& sink, char const* key,
  int& arg, int argc, char** argv)
{
  ++arg;
  if (arg >= argc) {
    fprintf(stderr, "Missing string for --%s.\n", key);
    return 0;
  }
  try {
    if (argv[arg])
      sink = argv[arg];
    else
      sink.clear();
    return 1;
  } catch (std::bad_alloc const&) {
    fprintf(stderr, "String broke --%s.\n", key);
    return 0;
  }
}

static bool tcmplxAtest_arg_fp_parse
  (tcmplxAtest_arg* user_data, int* a, int argc, char** argv)
{
  return tcmplxAtest_arg_parse_etc(user_data->font_path, "font-path", *a, argc, argv);
}
static bool tcmplxAtest_arg_prefixes_parse
  (tcmplxAtest_arg* user_data, int* a, int argc, char** argv)
{
  return tcmplxAtest_arg_parse_etc(user_data->font_path, "prefixes", *a, argc, argv);
}
static bool tcmplxAtest_arg_frequencies_parse
  (tcmplxAtest_arg* user_data, int* a, int argc, char** argv)
{
  return tcmplxAtest_arg_parse_etc(user_data->font_path, "frequencies", *a, argc, argv);
}
static bool tcmplxAtest_arg_ndirect_parse
  (tcmplxAtest_arg* user_data, int* a, int argc, char** argv)
{
  return tcmplxAtest_arg_parse_etc(user_data->font_path, "ndirect", *a, argc, argv);
}
static bool tcmplxAtest_arg_npostfix_parse
  (tcmplxAtest_arg* user_data, int* a, int argc, char** argv)
{
  return tcmplxAtest_arg_parse_etc(user_data->font_path, "npostfix", *a, argc, argv);
}


tcmplxAtest_fixlist_lex::tcmplxAtest_fixlist_lex(void) noexcept
  : p(nullptr), total(0u), left(0u), prefix_len(0)
{
  return;
}

int tcmplxAtest_fixlist_lex::start(char const* s) noexcept {
  this->p = nullptr;
  this->total = 0u;
  this->left = 0u;
  this->prefix_len = -2;
  if (s == nullptr) return -1;
  else {
    char const* q;
    for (q = s; *q != '\0'; ++q) {
      char* ep;
      size_t r_count = 1u;
      unsigned long int n = std::strtoul(q, &ep, 0);
      if ((*ep) != '\0' && (*ep) != ',' && (*ep) != '*') {
        return -1;
      } else if (n >
          static_cast<unsigned long>(std::numeric_limits<int>::max()))
      {
        /* overflow, so */return -2;
      } else {
        /* this is the prefix_len */
      }
      q = ep;
      if ((*q) == '*') {
        ++q;
        unsigned long int new_r = std::strtoul(q, &ep, 0);
        if (((*ep) != '\0' && (*ep) != ',')) {
          return -1;
        } else if (new_r >
            (std::numeric_limits<size_t>::max() - this->total))
        {
          /* overflow, so */return -2;
        } else if (new_r > 0u) {
          /* this is the repeat_count */
          r_count = (size_t)new_r;
        }
        q = ep;
      }
      this->total += r_count;
      if (*q == '\0') break;
    }
  }
  this->p = s;
  return 0;
}

int tcmplxAtest_fixlist_lex::next(void) noexcept {
  if (this->prefix_len == -2 || this->left == 0u) {
    /* start */
    char const* q = this->p;
    char* ep;
    size_t r_count = 1u;
    if ((*q) == '\0')
      return -1;
    this->prefix_len = (int)std::strtoul(q, &ep, 0);
    q = ep;
    if ((*q) == '*') {
      ++q;
      unsigned long int new_r = std::strtoul(q, &ep, 0);
      if (new_r > 0u) {
        r_count = (size_t)new_r;
      }
      q = ep;
    }
    this->left = r_count;
    if (*q == ',') ++q;
    this->p = q;
  }
  this->left -= 1u;
  return this->prefix_len;
}



int testfont_process_ex_arg(tcmplxAtest_arg* data, int* argi, int argc, char** argv)
{
  char* const opt = argv[*argi];
  if (opt[0] != '-' || opt[1] != '-')
    return false;
  for (auto const& arg : tcmplxAtest_arglist)
  {
    if (std::strcmp(arg.name, opt+2) != 0 || !arg.parse)
      continue;
    return (*arg.parse)(data, argi, argc, argv);
  }
  return false;
}


int testfont_do_main(reedkiln_entry const* lines, tcmplxAtest_arg* data,
  int argc, char** argv)
{
  int reargc = 1;
  auto* const data_ptr = static_cast<tcmplxAtest_arg*>(data);
  for (int argi = 1; argi < argc; ++argi)
  {
    char* const opt = argv[argi];
    argv[reargc] = opt;
    ++reargc;
    if (std::strcmp(opt, "-l") == 0 || std::strcmp(opt, "-h") == 0)
      continue;
    else if (std::strcmp(opt, "-s") == 0)
    {
      ++argi;
      if (argi < argc)
      {
        argv[reargc] = argv[argi];
        ++reargc;
      }
    }
    else if (testfont_process_ex_arg(data_ptr, &argi, argc, argv))
    {
      --reargc;
    }
  }
  return reedkiln_main(lines, reargc, argv, data_ptr);
}
