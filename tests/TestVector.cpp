/*
 *  Copyright (c) 2006 Yann Ollivier <yann.ollivier@normalesup.org>
 *                     Pierre Senellart <pierre@senellart.com>
 *  
 *  Permission is hereby granted, free of charge, to any person obtaining a
 *  copy of this software and associated documentation files (the
 *  "Software"), to deal in the Software without restriction, including
 *  without limitation the rights to use, copy, modify, merge, publish,
 *  distribute, sublicense, and/or sell copies of the Software, and to permit
 *  persons to whom the Software is furnished to do so, subject to the
 *  following conditions:
 *  
 *  The above copyright notice and this permission notice shall be included
 *  in all copies or substantial portions of the Software.
 *  
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 *  OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 *  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 *  NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 *  DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 *  OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 *  USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#include "tut/tut.h"

#include "TempFile.h"
#include "Vector.h"

using namespace lsg;

namespace tut {
  struct TestVectorData { };

  typedef test_group<TestVectorData> testgroup;
  typedef testgroup::object testobject;
  testgroup vector_testgroup("Vector");

  // A vector stored in a file should be loaded back unchanged
  template<> template<>
    void testobject::test<1>()
  {
    RowVector v(3);
    v[0]=1.5;
    v[1]=-2;
    v[2]=0.25;

    TempFile tmp;
    ensure("store",v.store(tmp.name()));

    RowVector w(tmp.name());
    ensure_equals("size",w.size(),v.size());
    for(unsigned int i=0;i<v.size();++i)
      ensure_equals("value",w[i],v[i]);
  }
}
