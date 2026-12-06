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

TEST(FocusSession, PausedDoesNotCountDown) {
    FocusSession session;
    session.start(1.0);
    session.setPaused(true);
    EXPECT_FALSE(session.update(120.0));
    EXPECT_TRUE(session.isActive());
    EXPECT_DOUBLE_EQ(session.remainingSeconds(), 60.0);
}

TEST(FocusSession, ResumeContinuesCountdown) {
    FocusSession session;
    session.start(1.0);
    session.update(20.0);
    session.setPaused(true);
    session.update(500.0);
    session.setPaused(false);
    EXPECT_FALSE(session.update(20.0));
    EXPECT_DOUBLE_EQ(session.remainingSeconds(), 20.0);
}

TEST(FocusSession, CannotPauseWithoutSession) {
    FocusSession session;
    session.setPaused(true);
    EXPECT_FALSE(session.isPaused());
}

TEST(FocusSession, StartingClearsPause) {
    FocusSession session;
    session.start(1.0);
    session.setPaused(true);
    session.start(1.0);
    EXPECT_FALSE(session.isPaused());
}