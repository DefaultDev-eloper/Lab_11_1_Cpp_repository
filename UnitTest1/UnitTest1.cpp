#include "pch.h"
#include "..\Lab_11_1_C++.cpp"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest111Cpp
{
    const char* FNAME = "t11_Cpp_test.txt";

    void WriteFile(const char* fname, const std::string& content)
    {
        std::ofstream fout(fname, std::ios::binary);
        fout << content;
    }

    bool Has(const std::string& content)
    {
        WriteFile(FNAME, content);
        bool r = HasAllLetters(FNAME);
        std::remove(FNAME);
        return r;
    }

    bool Inc(const std::string& content, char c)
    {
        WriteFile(FNAME, content);
        bool r = IncludeChar(FNAME, c);
        std::remove(FNAME);
        return r;
    }

    TEST_CLASS(UnitTest111Cpp)
    {
    public:

        TEST_METHOD(HasAllLetters_WordItself_True)
        {
            Assert::IsTrue(Has("while\n"));
        }

        TEST_METHOD(HasAllLetters_LettersInDifferentLines_True)
        {
            Assert::IsTrue(Has("w\nh\ni\nl\ne\n"));
        }

        TEST_METHOD(HasAllLetters_LettersScatteredInText_True)
        {
            Assert::IsTrue(Has("hello world\nwith the eagle\n"));
        }

        TEST_METHOD(HasAllLetters_RepeatedLetters_True)
        {
            Assert::IsTrue(Has("wwwhhhiiilllee\n"));
        }

        TEST_METHOD(HasAllLetters_LastLineWithoutNewline_True)
        {
            Assert::IsTrue(Has("wh\nile"));
        }

        TEST_METHOD(HasAllLetters_VeryLongLine_True)
        {
            Assert::IsTrue(Has(std::string(1000, 'x') + "while"));
        }

        TEST_METHOD(HasAllLetters_LettersFarApartInLongLine_True)
        {
            Assert::IsTrue(Has("w" + std::string(1000, 'x') + "hile"));
        }

        TEST_METHOD(HasAllLetters_MissingOneLetter_False)
        {
            Assert::IsFalse(Has("hile\n"));
            Assert::IsFalse(Has("wile\n"));
            Assert::IsFalse(Has("whle\n"));
            Assert::IsFalse(Has("whie\n"));
            Assert::IsFalse(Has("whil\n"));
        }

        TEST_METHOD(HasAllLetters_UppercaseLettersDoNotCount_False)
        {
            Assert::IsFalse(Has("WHILE\n"));
        }

        TEST_METHOD(HasAllLetters_UnrelatedText_False)
        {
            Assert::IsFalse(Has("abc def 123\n"));
        }

        TEST_METHOD(HasAllLetters_EmptyFile_False)
        {
            Assert::IsFalse(Has(""));
        }

        TEST_METHOD(HasAllLetters_FileDoesNotExist_False)
        {
            std::remove(FNAME);
            Assert::IsFalse(HasAllLetters(FNAME));
        }

        TEST_METHOD(IncludeChar_Found_True)
        {
            Assert::IsTrue(Inc("abc\n", 'b'));
        }

        TEST_METHOD(IncludeChar_FoundInLastLine_True)
        {
            Assert::IsTrue(Inc("a\nb\nc\n", 'c'));
        }

        TEST_METHOD(IncludeChar_NotFound_False)
        {
            Assert::IsFalse(Inc("abc\n", 'z'));
        }

        TEST_METHOD(IncludeChar_EmptyFile_False)
        {
            Assert::IsFalse(Inc("", 'a'));
        }

        TEST_METHOD(IncludeChar_FileDoesNotExist_False)
        {
            std::remove(FNAME);
            Assert::IsFalse(IncludeChar(FNAME, 'a'));
        }

        TEST_METHOD(FileExists_ExistingFile_True)
        {
            WriteFile(FNAME, "x\n");
            bool r = FileExists(FNAME);
            std::remove(FNAME);
            Assert::IsTrue(r);
        }

        TEST_METHOD(FileExists_MissingFile_False)
        {
            std::remove(FNAME);
            Assert::IsFalse(FileExists(FNAME));
        }
    };
}