#include "pch.h"
#include "CppUnitTest.h"
#include "../3.3іт/Source.cpp"   

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(DuplicateExistingValue)
        {
            Node* head = nullptr;
            Node* tail = nullptr;

            // Формуємо список: 1 -> 3 -> 5 -> 3 -> 7
            appendNode(head, tail, 1);
            appendNode(head, tail, 3);
            appendNode(head, tail, 5);
            appendNode(head, tail, 3);
            appendNode(head, tail, 7);

            // Дублюємо значення 3
            duplicateByValue(head, tail, 3);

            // Очікуваний результат: 1 -> 3 -> 3 -> 5 -> 3 -> 3 -> 7
            int expected[] = { 1, 3, 3, 5, 3, 3, 7 };
            Node* current = head;
            for (int i = 0; i < 7; i++) {
                Assert::IsNotNull(current);
                Assert::AreEqual(expected[i], current->data);
                current = current->next;
            }
            Assert::IsNull(current);

            freeList(head);
        }

        TEST_METHOD(DuplicateNonExistingValue)
        {
            Node* head = nullptr;
            Node* tail = nullptr;

            // Формуємо список: 1 -> 2 -> 4
            appendNode(head, tail, 1);
            appendNode(head, tail, 2);
            appendNode(head, tail, 4);

            // Дублюємо значення 3 (немає у списку)
            duplicateByValue(head, tail, 3);

            // Очікуваний результат: список без змін
            int expected[] = { 1, 2, 4 };
            Node* current = head;
            for (int i = 0; i < 3; i++) {
                Assert::IsNotNull(current);
                Assert::AreEqual(expected[i], current->data);
                current = current->next;
            }
            Assert::IsNull(current);

            freeList(head);
        }
    };
}
