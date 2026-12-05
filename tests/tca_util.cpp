
#include "testfont.hpp"
#include "text-complex-plus/access/util.hpp"
#include "reedkiln/reedkiln.h"
#include <array>
#include <memory>
#include <new>
#include <utility>
#include <cstdio>
#include <cstdlib>
#include <cstring>


struct x_with_a_dtor {
  int *x;
  int o;
  x_with_a_dtor(void) : x(nullptr), o(7) {}
  x_with_a_dtor(int *y, int v) : x(y), o(v) {}
  ~x_with_a_dtor() {
    if (x){ (*x)+=o;}
  }
};

static int test_util_alloc(void* data);
static int test_util_unique_cycle(void* data);
static int test_util_unique_stdptr(void* data);
static int test_util_unique_access(void* data);
static int test_util_unique_a_cycle(void* data);
static int test_util_unique_a_stdptr(void* data);
static int test_util_unique_a_index(void* data);
static int test_util_exchange(void* data);

static reedkiln_entry const tests_util[] = {
  {"access/util/alloc", test_util_alloc },
  {"access/util/unique/cycle", test_util_unique_cycle },
  {"access/util/unique/stdptr", test_util_unique_stdptr },
  {"access/util/unique/access", test_util_unique_access },
  {"access/util/unique_a/cycle", test_util_unique_a_cycle },
  {"access/util/unique_a/stdptr", test_util_unique_a_stdptr },
  {"access/util/unique_a/index", test_util_unique_a_index },
  {"access/util/exchange", test_util_exchange },
  {nullptr}
};




int test_util_alloc(void* data)
{
  (void)data;
  std::array<void*,3> ptr = {};
  unsigned long int lg = reedkiln_rand();
  ptr[0] = text_complex::access::util_op_new(0u);
  reedkiln_assert(!ptr[0]);
  ptr[0] = text_complex::access::util_op_new(sizeof(unsigned long int));
  reedkiln_assert(ptr[0]);
  /* store and retrieve number */{
    unsigned long int* const lgptr = static_cast<unsigned long int*>(ptr[0]);
    *lgptr = lg;
    reedkiln_assert(*lgptr == lg);
  }
  text_complex::access::util_op_delete(ptr[0]);
  text_complex::access::util_op_delete(nullptr);
  return Reedkiln_OK;
}

int test_util_unique_cycle(void* data)
{
  int x = 2;
  (void)data;
  /* scope */{
    text_complex::access::util_unique_ptr<x_with_a_dtor> p;
    /* make a new x */try {
      x_with_a_dtor* xd;
      xd = new x_with_a_dtor(&x, 5);
      p.reset(xd);
    } catch (std::bad_alloc const&) {
      return Reedkiln_IGNORE;
    }
  }
  reedkiln_assert(x == 7);
  return Reedkiln_OK;
}

int test_util_unique_stdptr(void* data)
{
  int x = 3;
  /* scope */{
    x_with_a_dtor* xd;
    std::unique_ptr<x_with_a_dtor> s1;
    /* make a new x */try {
      xd = new x_with_a_dtor(&x,8);
      s1.reset(xd);
    } catch (std::bad_alloc const&) {
      return Reedkiln_IGNORE;
    }
    reedkiln_assert(s1.get() == xd);
    reedkiln_assert(x == 3);
    text_complex::access::util_unique_ptr<x_with_a_dtor> p1(std::move(s1));
    reedkiln_assert(p1.get() == xd);
    reedkiln_assert(x == 3);
    s1 = std::move(p1);
    reedkiln_assert(s1.get() == xd);
    reedkiln_assert(p1.get() == nullptr);
    reedkiln_assert(x == 3);
    p1 = std::move(s1);
    reedkiln_assert(p1.get() == xd);
    reedkiln_assert(x == 3);
    switch (testfont_rand_int_range(0,3)) {
    case 0:
      break;
    case 1:
      {
      std::unique_ptr<x_with_a_dtor> s2(std::move(p1));
      reedkiln_assert(s2.get() == xd);
      reedkiln_assert(p1.get() == nullptr);
      reedkiln_assert(x == 3);
      } break;
    case 2:
      {
        text_complex::access::util_unique_ptr<
            x_with_a_dtor
          > p2(std::move(p1));
        reedkiln_assert(p2.get() == xd);
        reedkiln_assert(p1.get() == nullptr);
        reedkiln_assert(x == 3);
      }break;
    case 3:
      {
        text_complex::access::util_unique_ptr<
            x_with_a_dtor
          > p2;
        p2 = std::move(p1);
        reedkiln_assert(p2.get() == xd);
        reedkiln_assert(p1.get() == nullptr);
        reedkiln_assert(x == 3);
      }break;
    }
  }
  reedkiln_assert(x == 11);
  return Reedkiln_OK;
}

int test_util_unique_access(void* data)
{
  int y = testfont_rand_int_range(1,1024);
  int x = 2;
  (void)data;
  /* scope */{
    text_complex::access::util_unique_ptr<x_with_a_dtor> p;
    /* make a new x */try {
      x_with_a_dtor* xd;
      xd = new x_with_a_dtor(&x, y);
      p.reset(xd);
    } catch (std::bad_alloc const&) {
      return Reedkiln_IGNORE;
    }
    reedkiln_assert(y == p->o);
    reedkiln_assert(y == (*p).o);
  }
  reedkiln_assert(x == 2+y);
  return Reedkiln_OK;
}

int test_util_unique_a_cycle(void* data)
{
  int x = 2;
  (void)data;
  /* scope */{
    text_complex::access::util_unique_ptr<x_with_a_dtor[]> p;
    /* make new exes */try {
      int i;
      x_with_a_dtor* xd;
      xd = new x_with_a_dtor[5];
      for (i = 0; i < 5; ++i) {
        xd[i].x = &x;
        xd[i].o = i+1;
      }
      p.reset(xd);
    } catch (std::bad_alloc const&) {
      return Reedkiln_IGNORE;
    }
  }
  reedkiln_assert(x == 17);
  return Reedkiln_OK;
}

int test_util_unique_a_stdptr(void* data)
{
  int x = 3;
  /* scope */{
    x_with_a_dtor* xd;
    std::unique_ptr<x_with_a_dtor[]> s1;
    /* make a new x */try {
      xd = new x_with_a_dtor[5];
      for (int i = 0; i < 5; ++i) {
        xd[i].x = &x;
        xd[i].o = (i+1)*(i+1);
      }
      s1.reset(xd);
    } catch (std::bad_alloc const&) {
      return Reedkiln_IGNORE;
    }
    reedkiln_assert(s1.get() == xd);
    reedkiln_assert(x == 3);
    text_complex::access::util_unique_ptr<x_with_a_dtor[]> p1(std::move(s1));
    reedkiln_assert(p1.get() == xd);
    reedkiln_assert(x == 3);
    s1 = std::move(p1);
    reedkiln_assert(s1.get() == xd);
    reedkiln_assert(p1.get() == nullptr);
    reedkiln_assert(x == 3);
    p1 = std::move(s1);
    reedkiln_assert(p1.get() == xd);
    reedkiln_assert(x == 3);
    switch (testfont_rand_int_range(0,3)) {
    case 0:
      break;
    case 1:
      {
        std::unique_ptr<x_with_a_dtor[]> s2(std::move(p1));
        reedkiln_assert(s2.get() == xd);
        reedkiln_assert(p1.get() == nullptr);
        reedkiln_assert(x == 3);
      } break;
    case 2:
      {
        text_complex::access::util_unique_ptr<
            x_with_a_dtor[]
          > p2(std::move(p1));
        reedkiln_assert(p2.get() == xd);
        reedkiln_assert(p1.get() == nullptr);
        reedkiln_assert(x == 3);
      }break;
    case 3:
      {
        text_complex::access::util_unique_ptr<
            x_with_a_dtor[]
          > p2;
        p2 = std::move(p1);
        reedkiln_assert(p2.get() == xd);
        reedkiln_assert(p1.get() == nullptr);
        reedkiln_assert(x == 3);
      }break;
    }
  }
  reedkiln_assert(x == 58);
  return Reedkiln_OK;
}

int test_util_unique_a_index(void* data)
{
  std::array<unsigned int,20> nums = {};
  int sz = testfont_rand_int_range(1,20);
  unsigned int *arr;
  reedkiln_memrand(nums.data(), nums.size() * sizeof(unsigned));
  text_complex::access::util_unique_ptr<unsigned int[]> p;
  try {
    arr = new unsigned int[sz];
    for (int i = 0; i < sz; ++i) {
      arr[i] = nums[i];
    }
    p.reset(arr);
  } catch (std::bad_alloc const& ) {
    return Reedkiln_IGNORE;
  }
  reedkiln_assert(p.get() == arr);
  reedkiln_assert(p.get() != nums.data());
  reedkiln_assert(&p[0] == arr);
  /* compare array */{
    for (int i = 0; i < sz; ++i) {
      reedkiln_assert(p[i] == nums[i]);
    }
  }
  return Reedkiln_OK;
}


int test_util_exchange(void* data)
{
  unsigned int b;
  unsigned int const a = reedkiln_rand();
  unsigned int const c = reedkiln_rand();
  b = a;
  /* */{
    unsigned int const d = text_complex::access::util_exchange(b, c);
    reedkiln_assert(d == a);
  }
  reedkiln_assert(b == c);
  return Reedkiln_OK;
}



int main(int argc, char **argv) {
  return reedkiln_main(tests_util, argc, argv, nullptr);
}
