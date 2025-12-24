#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

struct TimeSlot
{
    int day;
    int startHour;
    int endHour;
};

template <typename T>
class ScheduleItem
{
public:
    T subject;
    string room;
    TimeSlot slot;

    ScheduleItem(T s, string r, TimeSlot ts)
    {
        subject = s;
        room = r;
        slot = ts;
    }

    bool operator&(const ScheduleItem<T>& other) const
    {
        if (slot.day != other.slot.day)
            return false;

        return !(slot.endHour <= other.slot.startHour ||
                 slot.startHour >= other.slot.endHour);
    }
};

template <typename T>
class Timetable
{
private:
    vector<ScheduleItem<T> > items;

public:
    bool addItem(const ScheduleItem<T>& item)
    {
        int i;
        for (i = 0; i < items.size(); i++)
        {
            if (items[i] & item)
            {
                cout << "Clash detected!" << endl;
                return false;
            }
        }

        items.push_back(item);
        return true;
    }

    void saveToFile(const string& filename) const
    {
        ofstream out(filename.c_str());
        int i;

        for (i = 0; i < items.size(); i++)
        {
            out << items[i].subject << ","
                << items[i].room << ","
                << items[i].slot.day << ","
                << items[i].slot.startHour << "-"
                << items[i].slot.endHour << endl;
        }

        out.close();
    }

    void display() const
    {
        int i;
        for (i = 0; i < items.size(); i++)
        {
            cout << items[i].subject << " in " << items[i].room
                 << " Day " << items[i].slot.day
                 << " (" << items[i].slot.startHour
                 << "-" << items[i].slot.endHour << ")"
                 << endl;
        }
    }
};

int main()
{
    Timetable<string> tt;

    ScheduleItem<string> s1("Maths", "Room101", TimeSlot{1, 9, 10});
    ScheduleItem<string> s2("Physics", "Room102", TimeSlot{1, 9, 11});
    ScheduleItem<string> s3("Chemistry", "Room103", TimeSlot{1, 11, 12});

    tt.addItem(s1);
    tt.addItem(s2);
    tt.addItem(s3);

    tt.display();
    tt.saveToFile("final_schedule.txt");

    return 0;
}

