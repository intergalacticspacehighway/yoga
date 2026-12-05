/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#include <gtest/gtest.h>
#include <yoga/Yoga.h>

// The layout margin of an auto margin is the space the margin takes, as CSS
// reports the used value of an auto margin (css-flexbox-1 §8.1).

namespace {

// A row 300 x 100 holding `item` 50 x 20 then a second item 50 x 20
YGNodeRef rowWithItemAndSibling(YGNodeRef item) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);
  YGNodeStyleSetAlignItems(root, YGAlignFlexStart);
  YGNodeStyleSetWidth(root, 300);
  YGNodeStyleSetHeight(root, 100);

  YGNodeStyleSetWidth(item, 50);
  YGNodeStyleSetHeight(item, 20);
  YGNodeInsertChild(root, item, 0);

  YGNodeRef sibling = YGNodeNew();
  YGNodeStyleSetWidth(sibling, 50);
  YGNodeStyleSetHeight(sibling, 20);
  YGNodeInsertChild(root, sibling, 1);
  return root;
}

} // namespace

TEST(YogaTest, auto_margin_layout_main_axis_start) {
  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeRef root = rowWithItemAndSibling(item);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(200, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(200, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeRight));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_main_axis_both) {
  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeStyleSetMarginAuto(item, YGEdgeRight);
  YGNodeRef root = rowWithItemAndSibling(item);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(100, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(100, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  ASSERT_FLOAT_EQ(100, YGNodeLayoutGetMargin(item, YGEdgeRight));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_main_axis_start_rtl) {
  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetMarginAuto(item, YGEdgeStart);
  YGNodeRef root = rowWithItemAndSibling(item);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionRTL);

  ASSERT_FLOAT_EQ(50, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(200, YGNodeLayoutGetMargin(item, YGEdgeStart));
  ASSERT_FLOAT_EQ(200, YGNodeLayoutGetMargin(item, YGEdgeRight));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeLeft));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_main_axis_column) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetWidth(root, 100);
  YGNodeStyleSetHeight(root, 300);

  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetHeight(item, 50);
  YGNodeStyleSetMarginAuto(item, YGEdgeBottom);
  YGNodeInsertChild(root, item, 0);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetTop(item));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeTop));
  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetMargin(item, YGEdgeBottom));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_cross_axis) {
  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetMarginAuto(item, YGEdgeTop);
  YGNodeRef root = rowWithItemAndSibling(item);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(80, YGNodeLayoutGetTop(item));
  ASSERT_FLOAT_EQ(80, YGNodeLayoutGetMargin(item, YGEdgeTop));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeBottom));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_cross_axis_both) {
  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetMarginAuto(item, YGEdgeTop);
  YGNodeStyleSetMarginAuto(item, YGEdgeBottom);
  YGNodeRef root = rowWithItemAndSibling(item);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(40, YGNodeLayoutGetTop(item));
  ASSERT_FLOAT_EQ(40, YGNodeLayoutGetMargin(item, YGEdgeTop));
  ASSERT_FLOAT_EQ(40, YGNodeLayoutGetMargin(item, YGEdgeBottom));

  YGNodeFreeRecursive(root);
}

// Stretching the item lays it out again after its owner has set its main-axis
// auto margin, which must keep that margin
TEST(YogaTest, auto_margin_layout_kept_through_stretch) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);
  YGNodeStyleSetWidth(root, 300);
  YGNodeStyleSetHeight(root, 100);

  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetWidth(item, 50);
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeInsertChild(root, item, 0);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(100, YGNodeLayoutGetHeight(item));
  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetMargin(item, YGEdgeLeft));

  YGNodeFreeRecursive(root);
}

// Without free space an auto margin takes none
TEST(YogaTest, auto_margin_layout_overflow) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);
  YGNodeStyleSetWidth(root, 100);
  YGNodeStyleSetHeight(root, 100);

  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetWidth(item, 150);
  YGNodeStyleSetHeight(item, 150);
  YGNodeStyleSetFlexShrink(item, 0);
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeStyleSetMarginAuto(item, YGEdgeTop);
  YGNodeInsertChild(root, item, 0);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetTop(item));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeTop));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_follows_relayout) {
  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeRef root = rowWithItemAndSibling(item);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);
  ASSERT_FLOAT_EQ(200, YGNodeLayoutGetMargin(item, YGEdgeLeft));

  // Less free space
  YGNodeStyleSetWidth(YGNodeGetChild(root, 1), 100);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);
  ASSERT_FLOAT_EQ(150, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(150, YGNodeLayoutGetMargin(item, YGEdgeLeft));

  // No longer auto
  YGNodeStyleSetMargin(item, YGEdgeLeft, 30);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);
  ASSERT_FLOAT_EQ(30, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(30, YGNodeLayoutGetMargin(item, YGEdgeLeft));

  // Auto again, then out of flow, where an auto margin is zero
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);
  ASSERT_FLOAT_EQ(150, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  YGNodeStyleSetPositionType(item, YGPositionTypeAbsolute);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeLeft));

  YGNodeFreeRecursive(root);
}

// A line of a wrapping container places its items by their alignment, without
// their cross-axis auto margins, which then take no space
TEST(YogaTest, auto_margin_layout_wrap_cross_axis) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);
  YGNodeStyleSetFlexWrap(root, YGWrapWrap);
  YGNodeStyleSetWidth(root, 300);
  YGNodeStyleSetHeight(root, 100);

  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetWidth(item, 50);
  YGNodeStyleSetHeight(item, 20);
  YGNodeStyleSetMarginAuto(item, YGEdgeTop);
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeInsertChild(root, item, 0);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  ASSERT_FLOAT_EQ(
      YGNodeLayoutGetTop(item), YGNodeLayoutGetMargin(item, YGEdgeTop));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_grid) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetDisplay(root, YGDisplayGrid);
  YGNodeStyleSetGridTemplateColumnsCount(root, 1);
  YGNodeStyleSetGridTemplateColumn(root, 0, YGGridTrackTypePoints, 300);
  YGNodeStyleSetGridTemplateRowsCount(root, 1);
  YGNodeStyleSetGridTemplateRow(root, 0, YGGridTrackTypePoints, 100);

  YGNodeRef item = YGNodeNew();
  YGNodeStyleSetWidth(item, 50);
  YGNodeStyleSetHeight(item, 20);
  YGNodeStyleSetMarginAuto(item, YGEdgeLeft);
  YGNodeStyleSetMarginAuto(item, YGEdgeTop);
  YGNodeStyleSetMarginAuto(item, YGEdgeBottom);
  YGNodeInsertChild(root, item, 0);
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(40, YGNodeLayoutGetTop(item));
  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeRight));
  ASSERT_FLOAT_EQ(40, YGNodeLayoutGetMargin(item, YGEdgeTop));
  ASSERT_FLOAT_EQ(40, YGNodeLayoutGetMargin(item, YGEdgeBottom));

  // The left margin is the inline-end margin, and takes the free space still
  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionRTL);

  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetLeft(item));
  ASSERT_FLOAT_EQ(250, YGNodeLayoutGetMargin(item, YGEdgeLeft));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(item, YGEdgeRight));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, auto_margin_layout_root) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetWidth(root, 50);
  YGNodeStyleSetHeight(root, 50);
  YGNodeStyleSetMarginAuto(root, YGEdgeLeft);
  YGNodeCalculateLayout(root, 300, 100, YGDirectionLTR);

  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetLeft(root));
  ASSERT_FLOAT_EQ(0, YGNodeLayoutGetMargin(root, YGEdgeLeft));

  YGNodeFreeRecursive(root);
}
