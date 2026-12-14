#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "JsonSerialization.hpp"

TEST(JsonSerializationTest, TaskRoundTripKeepsPlacementNotesAndSubtasks) {
    Task parent("Finish project", 2);
    parent.set_folder_name("School");
    parent.set_category_name("CS");
    parent.add_note("Review the final section");
    parent.get_duedate_obj().add_duedate(20261205);
    parent.get_time_obj().pick_duration(3);

    Task child("Write conclusion");
    child.add_note("Use the outline");
    parent.add_subtask(child);

    const nlohmann::json encoded = parent;
    const Task decoded = encoded.get<Task>();

    EXPECT_EQ(decoded.get_topic(), "Finish project");
    EXPECT_EQ(decoded.get_folder_name(), "School");
    EXPECT_EQ(decoded.get_category_name(), "CS");
    EXPECT_EQ(decoded.get_note(), "Review the final section");
    EXPECT_EQ(decoded.get_duedate_obj().get_duedate(), 20261205);
    EXPECT_EQ(decoded.get_time_obj().get_duration(), 60);
    ASSERT_EQ(decoded.get_subtasks().size(), 1u);
    EXPECT_EQ(decoded.get_subtasks()[0].get_topic(), "Write conclusion");
    EXPECT_EQ(decoded.get_subtasks()[0].get_note(), "Use the outline");
}

TEST(JsonSerializationTest, DashboardRoundTripKeepsCategoryColorsAndCounts) {
    Dashboard dashboard;
    dashboard.set_title("My Planner");
    dashboard.set_subtitle("user@example.com");
    dashboard.add_folder("School");
    Folder& school = dashboard.get_folders().back();
    school.add_category("CS", 2, "#123abc");

    Task task("Assignment");
    task.set_folder_name("School");
    task.set_category_name("CS");
    dashboard.add_task(task);

    const Dashboard decoded = nlohmann::json(dashboard).get<Dashboard>();

    ASSERT_EQ(decoded.get_folders().size(), 1u);
    EXPECT_EQ(decoded.get_folders()[0].get_name(), "School");
    EXPECT_EQ(decoded.get_folders()[0].get_category_names()[0], "CS");
    EXPECT_EQ(decoded.get_folders()[0].get_category_color("CS"), "#123abc");
    ASSERT_EQ(decoded.get_folders()[0].get_category_task_counts().size(), 1u);
    EXPECT_EQ(decoded.get_folders()[0].get_category_task_counts()[0], 2);
    ASSERT_EQ(decoded.get_tasks().size(), 1u);
    EXPECT_EQ(decoded.get_tasks()[0].get_folder_name(), "School");
    EXPECT_EQ(decoded.get_tasks()[0].get_category_name(), "CS");
    EXPECT_EQ(decoded.get_title(), "My Planner");
    EXPECT_EQ(decoded.get_subtitle(), "user@example.com");
}

