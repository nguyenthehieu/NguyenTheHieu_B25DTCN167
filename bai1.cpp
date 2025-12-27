#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

enum TaskStatus {
    IN_PROGRESS = 1,
    COMPLETED,
    FAILED
};

class Task {
private:
    int id;
    string content;
    int hours;
    string createdDate;
    TaskStatus status;

public:
    Task(int id, string content, int hours, string createdDate);

    int getId();
    TaskStatus getStatus();

    void setContent(string newContent);
    void setStatus(TaskStatus newStatus);

    string getStatusString();
    void display();
};

class TaskManager {
private:
    vector<Task> tasks;
    int nextId;

public:
    TaskManager();

    void showAllTasks();
    void addTask();
    void updateTaskContent();
    void changeTaskStatus();
    void filterByStatus();
};

int main() {
    TaskManager manager;
    int choice;

    do {
        cout << "\n------------------- MENU -------------------\n";
        cout << "1. Hien thi danh sach cong viec\n";
        cout << "2. Them cong viec\n";
        cout << "3. Cap nhat noi dung cong viec\n";
        cout << "4. Chuyen trang thai cong viec\n";
        cout << "5. Loc cong viec theo trang thai\n";
        cout << "6. Thoat\n";
        cout << "Lua chon: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.showAllTasks(); 
				break;
            case 2: manager.addTask(); 
				break;
            case 3: manager.updateTaskContent(); 	
				break;
            case 4: manager.changeTaskStatus(); 
				break;
            case 5: manager.filterByStatus(); 
				break;
            case 6: cout << "Thoat chuong trinh!\n"; 
				break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 6);

    return 0;
}

Task::Task(int id, string content, int hours, string createdDate) {
    this->id = id;
    this->content = content;
    this->hours = hours;
    this->createdDate = createdDate;
    this->status = IN_PROGRESS;
}

int Task::getId() {
    return id;
}

TaskStatus Task::getStatus() {
    return status;
}

void Task::setContent(string newContent) {
    content = newContent;
}

void Task::setStatus(TaskStatus newStatus) {
    status = newStatus;
}

string Task::getStatusString() {
    switch (status) {
        case IN_PROGRESS: return "Dang lam";
        case COMPLETED: return "Hoan thanh";
        case FAILED: return "Khong hoan thanh";
    }
    return "";
}

void Task::display() {
    cout << "ID: " << id
         << " | Noi dung: " << content
         << " | Thoi gian: " << hours << " gio"
         << " | Ngay tao: " << createdDate
         << " | Trang thai: " << getStatusString()
         << endl;
}

TaskManager::TaskManager() {
    nextId = 1;
}

void TaskManager::showAllTasks() {
    if (tasks.empty()) {
        cout << "Danh sach cong viec rong!\n";
        return;
    }
    for (Task &t : tasks) {
        t.display();
    }
}

void TaskManager::addTask() {
    string content, date;
    int hours;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nhap noi dung cong viec: ";
    getline(cin, content);

    cout << "Nhap thoi gian thuc hien (gio): ";
    cin >> hours;

    cout << "Nhap ngay tao (dd/MM/yyyy): ";
    cin >> date;

    tasks.push_back(Task(nextId++, content, hours, date));
    cout << "Them cong viec thanh cong!\n";
}

void TaskManager::updateTaskContent() {
    int id;
    cout << "Nhap ID cong viec can cap nhat: ";
    cin >> id;

    for (Task &t : tasks) {
        if (t.getId() == id) {
            string newContent;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nhap noi dung moi: ";
            getline(cin, newContent);
            t.setContent(newContent);
            cout << "Cap nhat thanh cong!\n";
            return;
        }
    }
    cout << "Khong tim thay cong viec!\n";
}

void TaskManager::changeTaskStatus() {
    int id, choice;
    cout << "Nhap ID cong viec: ";
    cin >> id;

    for (Task &t : tasks) {
        if (t.getId() == id) {
            if (t.getStatus() != IN_PROGRESS) {
                cout << "Chi duoc doi trang thai cong viec Dang lam!\n";
                return;
            }

            cout << "1. Hoan thanh\n2. Khong hoan thanh\nChon: ";
            cin >> choice;

            if (choice == 1)
                t.setStatus(COMPLETED);
            else if (choice == 2)
                t.setStatus(FAILED);
            else {
                cout << "Lua chon khong hop le!\n";
                return;
            }

            cout << "Doi trang thai thanh cong!\n";
            return;
        }
    }
    cout << "Khong tim thay cong viec!\n";
}

void TaskManager::filterByStatus() {
    int choice;
    cout << "Chon trang thai can loc:\n";
    cout << "1. Dang lam\n2. Hoan thanh\n3. Khong hoan thanh\n";
    cin >> choice;

    TaskStatus status = (TaskStatus)choice;
    bool found = false;

    for (Task &t : tasks) {
        if (t.getStatus() == status) {
            t.display();
            found = true;
        }
    }

    if (!found) {
        cout << "Khong co cong viec phu hop!\n";
    }
}

