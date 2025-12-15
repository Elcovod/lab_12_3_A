#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include <cstring>

#include "F:\Project\lab_12.3_A\source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestBinarySort
{
	TEST_CLASS(BinarySortTests)
	{
	public:

		TEST_METHOD(Test_CompareStudents)
		{
			// Випадок 1: Сортування за спеціальністю
			Student s1; s1.spec = KN;  // 0
			Student s2; s2.spec = INF; // 1
			Assert::AreEqual(-1, CompareStudents(s1, s2));

			// Випадок 2: Спеціальності рівні, сортування за Інформатикою
			Student s3; s3.spec = INF; s3.inform = 80;
			Student s4; s4.spec = INF; s4.inform = 90;
			// 80 < 90, тому очікуємо -1
			Assert::AreEqual(-1, CompareStudents(s3, s4));

			// Випадок 3: Все рівне, сортування за прізвищем
			Student s5; s5.spec = KN; s5.inform = 100; strcpy_s(s5.surname, "Andriyenko");
			Student s6; s6.spec = KN; s6.inform = 100; strcpy_s(s6.surname, "Borysenko");
			// "A..." < "B...", тому результат < 0
			Assert::IsTrue(CompareStudents(s5, s6) < 0);
		}

		TEST_METHOD(Test_PhysicalSort_FileChange)
		{
			const char* fname = "test_phys.bin";

			// 1. Створюємо файл вручну
			ofstream fout(fname, ios::binary);

			// Записуємо 3-х студентів у ЗВОРОТНОМУ порядку
			// 1-й у файлі: ME (має стати останнім)
			Student s1; s1.spec = ME; s1.inform = 50; strcpy_s(s1.surname, "C_Name");
			fout.write((char*)&s1, sizeof(Student));

			// 2-й у файлі: INF (має бути посередині)
			Student s2; s2.spec = INF; s2.inform = 50; strcpy_s(s2.surname, "B_Name");
			fout.write((char*)&s2, sizeof(Student));

			// 3-й у файлі: KN (має стати першим)
			Student s3; s3.spec = KN; s3.inform = 50; strcpy_s(s3.surname, "A_Name");
			fout.write((char*)&s3, sizeof(Student));

			fout.close();

			// 2. Викликаємо твою функцію
			PhysicalSort(fname);

			// 3. Перевіряємо, чи змінився порядок у файлі
			ifstream fin(fname, ios::binary);
			Student temp;

			// Першим має бути KN (A_Name)
			fin.read((char*)&temp, sizeof(Student));
			Assert::AreEqual((int)KN, (int)temp.spec);
			Assert::AreEqual(string("A_Name"), string(temp.surname));

			// Другим має бути INF (B_Name)
			fin.read((char*)&temp, sizeof(Student));
			Assert::AreEqual((int)INF, (int)temp.spec);

			// Третім має бути ME (C_Name)
			fin.read((char*)&temp, sizeof(Student));
			Assert::AreEqual((int)ME, (int)temp.spec);

			fin.close();
			remove(fname);
		}

		TEST_METHOD(Test_IndexSort_CorrectIndices)
		{
			const char* fname = "test_data.bin";
			const char* idxname = "test_data.bin.idx";

			// 1. Створюємо файл даних
			ofstream fout(fname, ios::binary);

			// Записуємо так: [0]=ME, [1]=INF, [2]=KN
			// Правильний порядок сортування: KN, INF, ME
			// Отже, індекси мають стати: 2, 1, 0

			Student s1; s1.spec = ME;  fout.write((char*)&s1, sizeof(Student)); // index 0
			Student s2; s2.spec = INF; fout.write((char*)&s2, sizeof(Student)); // index 1
			Student s3; s3.spec = KN;  fout.write((char*)&s3, sizeof(Student)); // index 2

			fout.close();

			// 2. Викликаємо індексне сортування
			IndexSort(fname, idxname);

			// 3. Перевіряємо файл ІНДЕКСІВ
			ifstream fIdx(idxname, ios::binary);
			int idxVal;

			// Перший індекс має вказувати на KN (це був запис №2)
			fIdx.read((char*)&idxVal, sizeof(int));
			Assert::AreEqual(2, idxVal);

			// Другий індекс має вказувати на INF (це був запис №1)
			fIdx.read((char*)&idxVal, sizeof(int));
			Assert::AreEqual(1, idxVal);

			// Третій індекс має вказувати на ME (це був запис №0)
			fIdx.read((char*)&idxVal, sizeof(int));
			Assert::AreEqual(0, idxVal);

			fIdx.close();

			// 4. Перевіряємо, що файл ДАНИХ не змінився
			ifstream fData(fname, ios::binary);
			Student check;
			fData.read((char*)&check, sizeof(Student));
			// Першим фізично все ще лежить ME
			Assert::AreEqual((int)ME, (int)check.spec);
			fData.close();

			remove(fname);
			remove(idxname);
		}

		TEST_METHOD(Test_GetFileCount)
		{
			const char* fname = "test_count.bin";
			ofstream fout(fname, ios::binary);

			Student s;
			// Записуємо 2 рази
			fout.write((char*)&s, sizeof(Student));
			fout.write((char*)&s, sizeof(Student));

			fout.close();

			int count = GetFileCount(fname);
			Assert::AreEqual(2, count);

			remove(fname);
		}
	};
}