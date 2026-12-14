# TASK MANAGER

## Project Description

- Task Manager is important to us because as students, we can easily get overwhelmed with the amount of work we need to do for all of our classes. As we progress in college, the classes also get more complex and detailed. So having the task manager be able to keep track of all of the things we need to do and also categorize them into all of our classes and clubs would be very helpful overall. This tool can also be used outside of school and won’t be limited to just educational purposes. It can also organize daily chores and activities, which is what makes this project so interesting. Additionally, it removes the stress and overwhelm of missing a deadline and helps organize life with effective time management, which boosts productivity.

## Release History

### Version 2.0 — Full-Stack Web Application (Independent Release)

**Author and developer:** [Prisha Saini](https://github.com)

Version 2.0 adds a browser-based planner while retaining the original terminal application as Version 1.0.

- `task_core` is a shared static C++17 library containing the existing task, due-date, time, category, folder, dashboard, account, and opening-page domain code.
- A `cpp-httplib` HTTP server exposes the REST API, and `nlohmann/json` serializes per-user dashboards to local `data_<sanitized_email>.json` files.
- The zero-build-step frontend in `www/` provides account screens, folders and categories, task priorities, notes and subtasks, and an interactive calendar.
- The original `task_manager` terminal executable and GoogleTest `run_tests` target remain available.

**Build and run**

Requirements: a C++17 compiler, CMake 3.14 or newer, and Git for fetching the header-only dependencies.

```sh
cmake -S . -B build
cmake --build build --target task_web
./build/task_web
```

Run the web application at [http://localhost:8080](http://localhost:8080) from the repository root so it can serve the `www/` directory.

> **Local-use note:** This release retains the legacy plaintext `accounts.dat` credential format and identifies API users by the `X-User-Email` header rather than an authenticated web session. Do not expose it to untrusted networks.

### Version 1.0 — Terminal CLI Application (Original Team Release)

- Meena Ormond: https://github.com/meenaormond
- Nabiha Islam: https://github.com/nabihai1
- Prisha Saini: https://github.com/PS-CodeCrafter
- Rhea Khurana: https://github.com/rkhur003-creator

> Authors: <[Meena Ormond](https://github.com/meenaormond)> <[Nabiha Islam](https://github.com/nabihai1)> <[Prisha Saini](https://github.com/PS-CodeCrafter)> <[Rhea Khurana](https://github.com/rkhur003-creator)>

Languages, tools, and technologies
- VS Code, C++

## Input:
- Tasks in the form of text, or "string"
- Selection or creation of a folder/category for what class the new task should be in
- A color, which is assigned to each category for easy sorting
- Due date of the new task, which is needed for task priority ranking
- Type of task such as recurring, one-time (checklist), or a meeting (short period of time)
- Smaller steps to take in order to complete the new task (optional)
- Note for the new task (optional)

## Output:
- Tasks under a category on a dashboard with assigned priority based on due date.
- Tasks with a darker color for high priority and light for lower priority.
- Priority of the task displayed as "high", "medium", or "low" based on the selected due date.
- Number of days left for each task depending on its due date.
- Each category or class is displayed with the chosen assigned color to easily differentiate.
- If you added smaller steps to complete a certain task, you can see them by clicking on that task.
- If you added a note to a task, it will be displayed as a triangle, which you can click on to view or edit it.
- Notifications that tell you when a task is due, or in how many hours.

## Features:
- Ability to create classes and assign specific tasks, assignments, and important dates to them.
- Rank tasks by priority based on the due date.
- Helps effectively time-block each task by allowing user to assign lengths to tasks
- Notification system to alert when the task is due.
- Have a clear interface where the user can clearly see when something is needed to be done, what category it falls under, and it's easy to fix.
- Tasks can be created with a click of the button, and can be given the necessary descriptions by the user.

## User Interface Specification, Navigation, Diagrams & Screenshots

<details>
<summary>View Original v1.0 UI Specifications, Diagrams &amp; Screenshots</summary>

## User Interface Specification
<img width="1253" height="257" alt="image" src="https://github.com/user-attachments/assets/c20c9b9c-f724-4eeb-8843-3c0286ee4d83" />

### Navigation Diagram
<img width="570" height="768" alt="image" src="https://github.com/user-attachments/assets/9f54633e-aa94-417c-b6d8-dd7798807494" />

- Navigating through the user interface.

### Screen Layouts

**General Layout:**

- There will be buttons that allow the user to move between different screens and folders
  - Back button: This button looks like a left arrow(←). It allows the user to return      to the previous screen
  - Add button: This button looks like the plus sign (+). It allows the user to create a   new class, task, or folder.
     - When users are using this button to create a new task, there will also be buttons that allow them to assign a due date to the task.

 - Color Assignments: This allows the user to assign colors to their classes or tasks based on their priority. A darker color represents higher priority, while a lighter color represents lower priority

**Types of Screens:**

Dashboard: This is the main/home screen of the app. On the top of this screen is the title of the page: “Dashboard”. This screen allows the user to see 2 folders (school and personal) and a calendar underneath which displays all their tasks from both folders. The user can open their “School” folder by simply clicking on it. This also applies to the “Personal” folder. Beside the calendar, there is also a “Task Overview” section which allows the user to see all of their tasks organized by category, due dates, and priority levels.

School Folder: On the top of this screen is the title of the page: “School”. Here the user can see all of their classes displayed next to each other. They can use the add button to create a new class. The user can then customize classes by color. For any of the classes they create, the user can also create a class-specific task using the appropriate add button. While creating this task, the user can assign a color priority label to it. Furthermore, if the task is too complex, the user can break it down into smaller tasks using the “Add subtask” button or simply add a note to it using the “Add note” button. If they are done with their business inside the “School” folder, the user can then use the back button to return to the Dashboard.

Personal Folder: On the top of this screen is the title of the page: “Personal.” Here, the user can see all tasks/things unrelated to school such as chores, appointments, and errands they have left to do. The user can still create categories/classes using the add button (similar to the “School” folder). The user can still customize these categories by color. For any of the categories they create, the user can also create a category-specific task using the appropriate add button. While creating this task, the user can assign a color priority label to it. If needed, they can also add a note to the task using the “Add note” button which is displayed as a triangle after being created. This can be edited and deleted later on. If they are done with their business inside the “Personal” folder, the user can then use the back button to return to the Dashboard.

## Class Diagram
<img width="568" height="409" alt="uml_class_diagram" src="https://github.com/user-attachments/assets/fa670364-e89b-41ee-86ad-31c704dd2de7" />

## New Class Diagram
<img width="452" height="391" alt="new class diagram" src="https://github.com/user-attachments/assets/92624924-afee-4ff7-a334-767620e3ceb3" />

## Original Screenshots
<img width="476" height="70" alt="Screenshot 2026-12-04 140953" src="https://github.com/user-attachments/assets/e000f544-69eb-42d2-b03b-fb242c0f40c0" />
<img width="472" height="119" alt="Screenshot 2026-12-04 141143" src="https://github.com/user-attachments/assets/66a3e3f0-c27d-475c-956d-96bb3ed08bdd" />
<img width="332" height="197" alt="Screenshot 2026-12-04 141454" src="https://github.com/user-attachments/assets/f68e30c7-35f3-4d63-b608-edbd65a5e4d2" />
<img width="161" height="143" alt="Screenshot 2026-12-04 141557" src="https://github.com/user-attachments/assets/2beb57b3-315e-44ca-80a5-057423c0cb79" />
<img width="284" height="460" alt="Screenshot 2026-12-04 141701" src="https://github.com/user-attachments/assets/a7b6fb20-6968-49a0-98ab-671a7637c458" />
<img width="365" height="422" alt="Screenshot 2026-12-04 144144" src="https://github.com/user-attachments/assets/ed6b3b30-404b-49a9-b59d-ae8a5ada5267" />

</details>

## Class Diagram and Single Responsibility Principle

Update: Task class breaks into Task, Time, and DueDate classes.
- We applied the Single Responsibility Principle which created the Time and DueDate classes from the Task class.
- Originally, the Task class had multiple responsibilities, such as creating and removing tasks, adding and removing due dates, picking the duration of tasks, and calculating task priority.
- Now, Task just provides the functionality of getting the topic or name of the task, adding and dropping a sub-task, and adding and dropping a note for a task.
- The DueDate class provides functionality for adding, dropping, and getting a due date for a task as well as checking to see if a task has a due date.
- Finally, the Time class calculates the priority of a task and allows the user to pick a duration for a task.

## Installation/Usage

**To run this project, you must first ensure that your computer is compatible with the following as the program relies on these tools:**
1) C++ 17
2) CMake version of at least 3.10
3) Git

**After building the project, run it in your terminal using the following command: ./build/task_manager**

1) When the program launches, you will see an opening page: Here, you can either create a new account or log into an existing one. If you choose to create a new account, you must set up a username and password to register it. Otherwise, log in with your existing username and password. If you enter invalid information, you will receive an error message.

2) After you've created an account or logged into an existing one, you will see the dashboard. Here you can do the following:
   1) Create a standalone task: Creates a task and you can assign a due date, duration, etc.
      - These are visible on the dashboard itself in order of due date
   2) Create folder: You can create a folder to organize groups of categories.
      1) You can add categories inside folders.

3) Task Specifications: You can assign a category to the task. Its priority will be ranked automatically. A priority level 1 represents high importance while a priority level 3 represents low importance. You can also add notes to your task if needed. These may specifiy information regarding completing the task or just additional information. You can press enter to skip this step. To assign a due date, you must enter the due date in the following format: YYYYMMDD. For example, if your task is due on December 10, 2026, you would type "20261210". Finally, you can set a duration for the task which determines how much time the task should take to complete. The duration ranges are as follows:
   Enter "1" to set a duration for 15 minutes.
   Enter "2" to set a duration for 30 minutes.
   Enter "3" to set a duration for 60 minutes.
   Enter "4" to set a duration for 120 minutes.
   Enter "0" to skip this step.

4) Folders and Categories: As mentioned earlier, folders can be created to group specific categories together. For example, a folder named school might have the following categories: "CS100", "CS061", "CS111". Overall, the purpose of this is to help you organize where your tasks are stored and how to view them.

We hope TaskManager helps you achieve your goals and that you find it helpful!

## Testing

To test the project, we used the googletest submodule, CMake, and Valgrind to help visualize if all of our tests worked as expected and that there were no memory leaks or other fatal issues.
