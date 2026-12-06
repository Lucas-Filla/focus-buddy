#include "app/focus_session.h"

#include <gtest/gtest.h>

TEST(FocusSession, StartsInactive) {
    FocusSession session;
    EXPECT_FALSE(session.isActive());
    EXPECT_DOUBLE_EQ(session.remainingSeconds(), 0.0);
}

TEST(FocusSession, StartSetsRemainingTime) {
    FocusSession session;
    session.start(25.0);
    EXPECT_TRUE(session.isActive());
    EXPECT_DOUBLE_EQ(session.remainingSeconds(), 25.0 * 60.0);
}

TEST(FocusSession, UpdateCountsDown) {
    FocusSession session;
    session.start(1.0);
    EXPECT_FALSE(session.update(15.0));
    EXPECT_DOUBLE_EQ(session.remainingSeconds(), 45.0);
}

TEST(FocusSession, FinishesExactlyOnce) {
    FocusSession session;
    session.start(1.0);
    EXPECT_FALSE(session.update(59.0));
    EXPECT_TRUE(session.update(1.0));
    EXPECT_FALSE(session.isActive());
    EXPECT_FALSE(session.update(1.0));
}

TEST(FocusSession, StopEndsWithoutFinishing) {
    FocusSession session;
    session.start(1.0);
    session.stop();
    EXPECT_FALSE(session.isActive());
    EXPECT_FALSE(session.update(120.0));
}

TEST(FocusSession, ZeroMinutesDoesNotStart) {
    FocusSession session;
    session.start(0.0);
    EXPECT_FALSE(session.isActive());
}