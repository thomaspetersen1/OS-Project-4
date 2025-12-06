#include <iostream>
#include <vector>
#include <string>
#include <deque>
using namespace std;


int contains(vector<int> v, int value) {
    for (int i = 0; i < v.size(); i++) {
        if (v.at(i) == value) return i;
    }
    return -1; // not in frame
}

void print_time_step(int index, vector<int> frame) {
    cout << "time step " << index << ": ";
    for (int page: frame) {
        cout << page << " ";
    }
    cout << endl;
}

int least_recently_used(int frames, vector<int>pages) {
    int page_faults = 0;
    vector<int> page_frame;
    vector<int> last_used(frames, -1); // track when each slot in page_frame was last used

    for (int i = 0; i < pages.size(); i++) {
        int page = pages.at(i);
        // check if the page is already in the page frame
        int frame_index = contains(page_frame, page);

        // page hit
        if (frame_index != -1) {
            // page would be now be the most recently used so update it to the currrent timetstep
            last_used[frame_index] = i;
        }

        // page fault
        else { 
            page_faults++;

            // check if frame is full, if so remove the least recently used page
            if (page_frame.size() == frames) {
                int lru_index = 0;
                int min_time = last_used[0];

                // loop to find the least index 
                for (int j = 1; j < last_used.size(); j++) {
                    if (last_used[j] < min_time) {
                        lru_index = j;
                        min_time = last_used[j];
                    }
                }

                // set page frame to the lru_index
                page_frame[lru_index] = page;
                last_used[lru_index] = i; // set new page to current time
            } 
            // not full case
            else {
                // add current page to frame
                page_frame.push_back(page);
                last_used[page_frame.size() - 1] = i;
            }
        }
        // end of each loop print the time step
        print_time_step(i, page_frame);
    }

    return page_faults;
}





int main() {
    int frames = 0; // number of frames allocated for a process
    vector<int> page_step; // page at each time step
    int page_faults;
    
    string dummy;
    int page;

    cin >> dummy >> frames; // ship word frames and get number

    while (cin >> page) { // for each inputed value, store it into a vector
        page_step.push_back(page);
    }
    
    // print page_step
    for (int p: page_step) {
        cout << p << " ";
    }
    cout << endl;
    cout << "Page replacement using LRU" << endl;

    page_faults = least_recently_used(frames, page_step);
    cout << "total number of page faults = " << page_faults;

    return 0;
}