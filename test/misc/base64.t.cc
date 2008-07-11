#include "osl/misc/base64.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

using namespace osl;
extern bool isShortTest;

class Base64Test : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( Base64Test );
  CPPUNIT_TEST( testEncodeA );
  CPPUNIT_TEST( testEncodeB );
  CPPUNIT_TEST( testEncodeQUJDREVGRw );
  CPPUNIT_TEST_SUITE_END();
public:
  void testEncodeA();
  void testEncodeB();
  void testEncodeQUJDREVGRw();
};

void Base64Test::testEncodeA() {
  boost::dynamic_bitset<> bits(6);
  bits[0] = 0;
  bits[1] = 0;
  bits[2] = 0;
  bits[3] = 0;
  bits[4] = 0;
  bits[5] = 0;
  const std::string ret = osl::misc::base64Encode(bits);
  CPPUNIT_ASSERT_EQUAL(std::string("A==="), ret);
}

void Base64Test::testEncodeB() {
  boost::dynamic_bitset<> bits(6); // 000001
  bits[0] = 1;
  bits[1] = 0;
  bits[2] = 0;
  bits[3] = 0;
  bits[4] = 0;
  bits[5] = 0;  
  const std::string ret = osl::misc::base64Encode(bits);
  CPPUNIT_ASSERT_EQUAL(std::string("B==="), ret);
}

void Base64Test::testEncodeQUJDREVGRw() {
  boost::dynamic_bitset<> bits(7*8); // ABCDEFG
  bits = boost::dynamic_bitset<>(7*8, 0x41ul) << 6*8 |
         boost::dynamic_bitset<>(7*8, 0x42ul) << 5*8 |
         boost::dynamic_bitset<>(7*8, 0x43ul) << 4*8 |
         boost::dynamic_bitset<>(7*8, 0x44ul) << 3*8 |
         boost::dynamic_bitset<>(7*8, 0x45ul) << 2*8 |
         boost::dynamic_bitset<>(7*8, 0x46ul) << 1*8 |
         boost::dynamic_bitset<>(7*8, 0x47ul);

  const std::string ret = osl::misc::base64Encode(bits);
  CPPUNIT_ASSERT_EQUAL(std::string("wRGVERDJUQ=="), ret);
}

CPPUNIT_TEST_SUITE_REGISTRATION(Base64Test);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
