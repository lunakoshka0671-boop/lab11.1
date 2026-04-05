#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab11.1/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab24
{
    TEST_CLASS(UnitTestLab24)
    {
    public:

        TEST_METHOD(TestIsLatinLetter_Uppercase)
        {
            Assert::IsTrue(isLatinLetter('A'));
            Assert::IsTrue(isLatinLetter('Z'));
        }

        TEST_METHOD(TestIsLatinLetter_Lowercase)
        {
            Assert::IsTrue(isLatinLetter('a'));
            Assert::IsTrue(isLatinLetter('z'));
        }

        TEST_METHOD(TestIsLatinLetter_NotLatin)
        {
            Assert::IsFalse(isLatinLetter('1'));
            Assert::IsFalse(isLatinLetter('#'));
            Assert::IsFalse(isLatinLetter('Я'));
        }

        TEST_METHOD(TestCopyLatinLetters)
        {
            string sourceFile = "test_source.txt";
            string resultFile = "test_result.txt";

            // Створюємо тестовий файл
            {
                ofstream fout(sourceFile, ios::binary);
                char data[] = { 'A', '1', 'b', '#', 'Z', '9', 'm' };
                for (char ch : data)
                    fout.write(&ch, sizeof(ch));
                fout.close();
            }

            // Викликаємо функцію
            copyLatinLetters(sourceFile, resultFile);

            // Зчитуємо результат
            string result = "";
            {
                ifstream fin(resultFile, ios::binary);
                char ch;
                while (fin.read(&ch, sizeof(ch)))
                    result += ch;
                fin.close();
            }

            Assert::AreEqual(string("AbZm"), result);
        }
    };
}
