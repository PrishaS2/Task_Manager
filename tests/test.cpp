#include <gtest/gtest.h>
#include "Dashboard.hpp"
#include "Task.hpp"
#include "DueDate.hpp"
#include "Time.hpp"

// ---------- Task basics ----------
TEST(TaskTest, TopicGetterAndSetter) {
    Task t("Homework");
    EXPECT_EQ(t.get_topic(), "Homework");
    t.set_topic("Lab");
    EXPECT_EQ(t.get_topic(), "Lab");
}

TEST(TaskTest, NoteAddAndDrop) {
    Task t("Homework");
    t.add_note("due soon");
    EXPECT_EQ(t.get_note(), "due soon");
    t.drop_note();
    EXPECT_EQ(t.get_note(), "");
}

TEST(TaskTest, DropSubtaskOutOfRangeDoesNothing) {
    Task t("Parent");
    t.add_subtask(Task("Child"));
    t.drop_subtask(5);
    EXPECT_EQ(t.get_subtasks().size(), 1u);
}

TEST(TaskTest, DropSubtaskValidIndex) {
    Task t("Parent");
    t.add_subtask(Task("Child"));
    t.drop_subtask(0);
    EXPECT_EQ(t.get_subtasks().size(), 0u);
}

TEST(TaskTest, SameAsComparesTopicDueDateAndRank) {
    Task a("A"), b("A");
    EXPECT_TRUE(a.same_as(b));
    b.get_duedate_obj().add_duedate(20261201);
    EXPECT_FALSE(a.same_as(b));
}

// ---------- DueDate ----------
TEST(DueDateTest, DefaultHasNoDueDate) {
    DueDate d;
    EXPECT_FALSE(d.has_duedate());
}

TEST(DueDateTest, AddAndDrop) {
    DueDate d;
    d.add_duedate(20261201);
    EXPECT_TRUE(d.has_duedate());
    EXPECT_EQ(d.get_duedate(), 20261201);
    d.drop_duedate();
    EXPECT_FALSE(d.has_duedate());
}

// ---------- Time ----------
TEST(TimeTest, PickDurationMapsChoices) {
    Time t;
    t.pick_duration(1); EXPECT_EQ(t.get_duration(), 15);
    t.pick_duration(2); EXPECT_EQ(t.get_duration(), 30);
    t.pick_duration(3); EXPECT_EQ(t.get_duration(), 60);
    t.pick_duration(4); EXPECT_EQ(t.get_duration(), 120);
    t.pick_duration(99); EXPECT_EQ(t.get_duration(), 0);
}

TEST(TimeTest, DurationLabel) {
    Time t;
    EXPECT_EQ(t.get_duration_label(), "Unscheduled");
    t.pick_duration(2);
    EXPECT_EQ(t.get_duration_label(), "30 min");
}

TEST(TimeTest, SetRank) {
    Time t;
    t.set_rank(5);
    EXPECT_EQ(t.get_rank(), 5);
}

TEST(TimeTest, CalcPriority) {
    Time t;
    t.set_rank(1); EXPECT_EQ(t.calc_priority(), 3);
    t.set_rank(2); EXPECT_EQ(t.calc_priority(), 2);
    t.set_rank(3); EXPECT_EQ(t.calc_priority(), 1);
    // update these if you loosen the thresholds in Time.cpp
}

// ---------- assign_ranks ----------
TEST(RankTest, EarlierDueDateGetsRankOne) {
    vector<Task> tasks = {Task("Later"), Task("Sooner")};
    tasks.at(0).get_duedate_obj().add_duedate(20261201);
    tasks.at(1).get_duedate_obj().add_duedate(20261105);
    assign_ranks(tasks);
    EXPECT_EQ(tasks.at(1).get_time_obj().get_rank(), 1);
    EXPECT_EQ(tasks.at(0).get_time_obj().get_rank(), 2);
}

TEST(RankTest, NoDueDateRanksLast) {
    vector<Task> tasks = {Task("NoDate"), Task("HasDate")};
    tasks.at(1).get_duedate_obj().add_duedate(20261201);
    assign_ranks(tasks);
    EXPECT_EQ(tasks.at(1).get_time_obj().get_rank(), 1);
    EXPECT_EQ(tasks.at(0).get_time_obj().get_rank(), 2);
}

TEST(RankTest, ShorterDurationBreaksDueDateTie) {
    vector<Task> tasks = {Task("Long"), Task("Short")};
    tasks.at(0).get_duedate_obj().add_duedate(20261201);
    tasks.at(1).get_duedate_obj().add_duedate(20261201);
    tasks.at(0).get_time_obj().pick_duration(3);  // 60 min
    tasks.at(1).get_time_obj().pick_duration(1);  // 15 min
    assign_ranks(tasks);
    EXPECT_EQ(tasks.at(1).get_time_obj().get_rank(), 1);
    EXPECT_EQ(tasks.at(0).get_time_obj().get_rank(), 2);
}

TEST(RankTest, TiesBrokenAlphabetically) {
    vector<Task> tasks = {Task("B"), Task("A")};
    assign_ranks(tasks);
    EXPECT_EQ(tasks.at(1).get_time_obj().get_rank(), 1);
    EXPECT_EQ(tasks.at(0).get_time_obj().get_rank(), 2);
}

TEST(RankTest, DoesNotReorderVector) {
    vector<Task> tasks = {Task("Z"), Task("A")};
    assign_ranks(tasks);
    EXPECT_EQ(tasks.at(0).get_topic(), "Z");
    EXPECT_EQ(tasks.at(1).get_topic(), "A");
}

TEST(RankTest, EmptyVectorIsFine) {
    vector<Task> tasks;
    assign_ranks(tasks);
    EXPECT_TRUE(tasks.empty());
}

// ---------- free functions ----------
TEST(TaskListTest, RemoveDuplicates) {
    vector<Task> tasks = {Task("A"), Task("A"), Task("B")};
    EXPECT_EQ(remove_duplicates(tasks), 1);
    EXPECT_EQ(tasks.size(), 2u);
}

TEST(TaskListTest, AllHaveDueDate) {
    vector<Task> tasks = {Task("A"), Task("B")};
    EXPECT_FALSE(all_have_duedate(tasks));
    tasks.at(0).get_duedate_obj().add_duedate(20261201);
    tasks.at(1).get_duedate_obj().add_duedate(20261202);
    EXPECT_TRUE(all_have_duedate(tasks));
}

TEST(TaskListTest, TasksDueSortedSkipsUndatedAndSorts) {
    vector<Task> tasks = {Task("Late"), Task("NoDate"), Task("Early")};
    tasks.at(0).get_duedate_obj().add_duedate(20261220);
    tasks.at(2).get_duedate_obj().add_duedate(20261101);
    vector<Task> sorted = tasks_due_sorted(tasks);
    ASSERT_EQ(sorted.size(), 2u);
    EXPECT_EQ(sorted.at(0).get_topic(), "Early");
    EXPECT_EQ(sorted.at(1).get_topic(), "Late");
}

TEST(DashboardTest, RemovingFolderDeletesOnlyItsTasksAndCategories) {
    Dashboard dashboard;
    dashboard.add_folder("Personal");
    dashboard.add_folder("School");
    dashboard.get_folders()[0].add_category("Errands", 0, "#ab1234");
    dashboard.get_folders()[1].add_category("CS", 0, "#1234ab");

    Task personal_task("Wash clothes");
    personal_task.set_folder_name("Personal");
    personal_task.set_category_name("Errands");
    dashboard.add_task(personal_task);

    Task school_task("Finish assignment");
    school_task.set_folder_name("School");
    school_task.set_category_name("CS");
    dashboard.add_task(school_task);
    dashboard.add_task(Task("Unassigned task"));

    dashboard.remove_folder("Personal");

    ASSERT_EQ(dashboard.get_folders().size(), 1u);
    EXPECT_EQ(dashboard.get_folders()[0].get_name(), "School");
    ASSERT_EQ(dashboard.get_folders()[0].get_category_names().size(), 1u);
    EXPECT_EQ(dashboard.get_folders()[0].get_category_names()[0], "CS");
    ASSERT_EQ(dashboard.get_tasks().size(), 2u);
    EXPECT_EQ(dashboard.get_tasks()[0].get_topic(), "Finish assignment");
    EXPECT_EQ(dashboard.get_tasks()[1].get_topic(), "Unassigned task");
}
