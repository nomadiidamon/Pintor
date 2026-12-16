#include <pintor/renderer/core/Span.hpp>

#include <gtest/gtest.h>

#include <vector>

namespace pintor::renderer {
	namespace {

		TEST(SpanTests, DefaultConstructionCreatesEmptySpan) {
			const Span<int> span;

			EXPECT_EQ(span.data(), nullptr);
			EXPECT_EQ(span.size(), 0u);
			EXPECT_EQ(span.size_bytes(), 0u);
			EXPECT_TRUE(span.empty());
			EXPECT_EQ(span.begin(), span.end());
		}

		TEST(SpanTests, ConstructsFromPointerAndSize) {
			int values[] = { 1, 2, 3 };
			Span<int> span(values, 3);

			EXPECT_EQ(span.data(), values);
			EXPECT_EQ(span.size(), 3u);
			EXPECT_EQ(span.size_bytes(), sizeof(values));
			EXPECT_FALSE(span.empty());
		}

		TEST(SpanTests, ConstructsFromContiguousContainer) {
			std::vector<int> values{ 4, 5, 6 };
			Span<int> span(values);

			EXPECT_EQ(span.data(), values.data());
			EXPECT_EQ(span.size(), values.size());
			EXPECT_EQ(span[1], 5);
		}

		TEST(SpanTests, ConvertsToSpanOfConstElements) {
			int values[] = { 7, 8 };
			Span<int> mutable_span(values, 2);
			Span<const int> const_span(mutable_span);

			EXPECT_EQ(const_span.data(), values);
			EXPECT_EQ(const_span.size(), 2u);
			EXPECT_EQ(const_span[0], 7);
		}

		TEST(SpanTests, ProvidesMutableElementAccessAndIteration) {
			int values[] = { 1, 2, 3 };
			Span<int> span(values, 3);

			span[1] = 9;
			EXPECT_EQ(values[1], 9);
			EXPECT_EQ(*span.begin(), 1);
			EXPECT_EQ(*(span.end() - 1), 3);
		}

	} // namespace
} // namespace pintor::renderer
