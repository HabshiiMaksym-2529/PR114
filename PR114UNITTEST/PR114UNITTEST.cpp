#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\PR11.x\PR11.4\PR114\PR114.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace PR114UNITTEST
{
	TEST_CLASS(PR114UNITTEST)
	{
	public:
		
		TEST_METHOD(TestSortByTotalPrice)
		{
			const char* fname = "test_tovary.dat";

			Tovar t1 = { "Хліб", "АТБ", 20.0, 2.0, "шт." };        // 40
			Tovar t2 = { "Цукор", "Сільпо", 30.0, 5.0, "кг" };     // 150
			Tovar t3 = { "Молоко", "Рукавичка", 50.0, 1.0, "шт." };// 50

			ofstream fout(fname, ios::binary | ios::trunc);
			fout.write((char*)&t1, sizeof(Tovar));
			fout.write((char*)&t2, sizeof(Tovar));
			fout.write((char*)&t3, sizeof(Tovar));
			fout.close();

			SortByTotalPrice(fname);

			ifstream fin(fname, ios::binary);
			Tovar r1, r2, r3;
			fin.read((char*)&r1, sizeof(Tovar));
			fin.read((char*)&r2, sizeof(Tovar));
			fin.read((char*)&r3, sizeof(Tovar));
			fin.close();

			Assert::AreEqual(0, strcmp(r1.nazva, "Хліб"));
			Assert::AreEqual(0, strcmp(r2.nazva, "Молоко"));
			Assert::AreEqual(0, strcmp(r3.nazva, "Цукор"));

			Assert::AreEqual(40.0, TotalPrice(r1), 0.001);
			Assert::AreEqual(50.0, TotalPrice(r2), 0.001);
			Assert::AreEqual(150.0, TotalPrice(r3), 0.001);

			remove(fname);
		}
	};
}
