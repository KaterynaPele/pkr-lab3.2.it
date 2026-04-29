#include "pch.h"
#include "CppUnitTest.h"
#include <vector>
#include <initializer_list>
#include "../lab3.2.it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    private:
        static Node* CreateList(std::initializer_list<int> values)
        {
            Node* head = nullptr;
            for (int v : values)
            {
                appendNode(head, v);
            }
            return head;
        }

        static std::vector<int> ToVector(const Node* head)
        {
            std::vector<int> result;
            const Node* current = head;
            while (current != nullptr)
            {
                result.push_back(current->value);
                current = current->next;
            }
            return result;
        }

        static void AssertListEquals(const Node* head, const std::vector<int>& expected)
        {
            std::vector<int> actual = ToVector(head);

            Assert::AreEqual(
                static_cast<int>(expected.size()),
                static_cast<int>(actual.size()),
                L"List sizes are different"
            );

            for (size_t i = 0; i < expected.size(); ++i)
            {
                Assert::AreEqual(expected[i], actual[i], L"List element mismatch");
            }
        }

    public:

        TEST_METHOD(BuildListFromVector_ShouldPreserveOrder)
        {
            Node* head = buildListFromVector({ 5, 2, 7, 8 });
            AssertListEquals(head, { 5, 2, 7, 8 });
            clearList(head);
        }

        TEST_METHOD(CreateEvenList_ShouldContainOnlyEvenValues)
        {
            Node* source = CreateList({ 1, 2, 3, 4, 5, 6 });
            Node* even = createEvenList(source);

            AssertListEquals(even, { 2, 4, 6 });

            clearList(source);
            clearList(even);
        }

        TEST_METHOD(FindMaxValue_ShouldReturnTrueAndCorrectMax)
        {
            Node* head = CreateList({ -10, -3, -25, -1 });
            int maxValue = 0;

            bool ok = findMaxValue(head, maxValue);

            Assert::IsTrue(ok, L"findMaxValue should return true for non-empty list");
            Assert::AreEqual(-1, maxValue, L"Incorrect maximum value");

            clearList(head);
        }

        TEST_METHOD(FindMaxValue_EmptyList_ShouldReturnFalse)
        {
            Node* head = nullptr;
            int maxValue = 123;

            bool ok = findMaxValue(head, maxValue);

            Assert::IsFalse(ok, L"findMaxValue should return false for empty list");
        }

        TEST_METHOD(ReverseList_ShouldReverseElements)
        {
            Node* head = CreateList({ 5, 2, 7, 8 });

            reverseList(head);

            AssertListEquals(head, { 8, 7, 2, 5 });
            clearList(head);
        }

        TEST_METHOD(ClearList_ShouldSetHeadToNull)
        {
            Node* head = CreateList({ 10, 20, 30 });

            clearList(head);

            Assert::IsNull(head, L"Head should be nullptr after clearList");
        }
    };
}
