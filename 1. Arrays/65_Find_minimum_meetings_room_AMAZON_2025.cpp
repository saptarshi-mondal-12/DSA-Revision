#include<iostream>
#include<bits/stdc++.h>
using namespace std;

/* Q. Meeting rooms - Find minimum meeting rooms - Amazon 2 times  

SAME Q. Minimum Platforms

Given two arrays start[] and end[] such that start[i] is the starting time of ith meeting and end[i] is the ending time of ith meeting. Task is to find minimum number of rooms required to attend all meetings.

Note: A person can also attend a meeting if it's starting time is same as the previous meeting's ending time.


Input: start[] = [1, 10, 7], end[] = [4, 15, 10]
Output: 1
Explanation: Since all the meetings are held at different times, it is possible to attend all the meetings in a single room.

Input: start[] = [2, 9, 6], end[] = [4, 12, 10]
Output: 2
Explanation: 1st and 2nd meetings can be attended at one room but for 3rd meeting another room is required.



We don't care about the order of MEETINGS. We care about how many MEETINGS are present at the time simultaneously.
We need to find the minimum number of rooms required to conduct all meetings without any overlap.

1. Intuition – Why do we sort?
The first observation is:

We don't care about the original order of meetings. We care about how many meetings are happening simultaneously at any given time.

So, we sort both arrays independently:

Sort start[] to process meeting start times in chronological order.

Sort end[] to process meeting end times in chronological order.

Why?

Because we want to know which event happens next: a new meeting starts or an existing meeting ends.

2. Two-pointer approach
We use two pointers:

i points to the next meeting's starting time.

j points to the next meeting's ending time.

We also maintain two variables:

rooms – tracks the currently occupied rooms.

ans – tracks the maximum number of rooms required at any point.

Now compare start[i] and end[j].

Case 1: start[i] < end[j]

A new meeting starts before the earliest ongoing meeting ends.

We need one additional room.

Increment rooms.

Move i forward.

Case 2: start[i] >= end[j]

An existing meeting has ended before or exactly when the next meeting starts.

We can reuse that room.

Decrement rooms.

Move j forward.

Since a meeting can start at exactly the time another meeting ends, we use >= in the second condition.

After every operation, update:


cpp
ans = max(ans, rooms);
Finally, return ans.
-----------------------------------------------------------------------------------------------------------------------------------------

NOTE : LEARN CUSTOM COMPRATOR 

If input given like this {{start,end}, {start,end}, {start,end}, {start,end}} how to sort? 
(sorting rule - meetings with earlier end times are prioritized)

*/


int brute_getMinimumRooms(vector<int>&start, vector<int>&end){
    // Time complexity: O(n^2)
    // Space complexity: O(1)

    /* The idea  is to go through each meeting's start and end times, comparing them with every other meeting to identify any overlap. In other words, for each meeting, we assess how many other meetings are taking place in the room at the same time and maximum among all these meeting will be our required answer.
    */

    int n=start.size();
    int result=0;

    for(int i=0;i<n;i++){
        int room=1;
        for(int j=0;j<n;j++){

            if(i!=j){
                // Increment room when there is an overlap
                // {3,6} {2,5}
                if (start[i] >= start[j] && end[j]>start[i]){
                    room++;
                }
            }
        }
        result=max(result, room);
    }
    return result;
}



int optimal_getMinimumRooms(vector<int>&start, vector<int>&end){
    // Time complexity: O(n * log n)
    // Space complexity: O(1)

    /* The Idea is to use sorting and two-pointer technique to reduce the time complexity. First, we sort the start and end time arrays of all meetings. Then, using two pointers, we traverse through both arrays to find minimum rooms required.

    Whenever we encounter the start time of a meeting, we increase the room count. Similarly, when we encounter the end time of a meeting, we decrease the room count. The maximum value of the room count at any point during this process represents the minimum number of rooms needed to host all the meetings.
    */


    int n=start.size();

    // sorting the start and end time of meetings
    sort(start.begin(), start.end());
    sort(end.begin(), end.end());

    // {2,6,9}
    // {4,10,12}


    int result=0;
    int room=0;
    int i=0, j=0;

    while(i<n){
        // encountered start time of meeting.
        if(start[i] < end[j]){
            room++;
            i++;
        }

        // encountered end time of meeting.
        else{
            room--;
            j++;

        }
        result=max(result, room);
    }

    return result;
}

int main(){
    // vector<int>start={1,10,7};
    // vector<int>end={4,15,10};

    // vector<int>start={2,9,6};
    // vector<int>end={4,12,10};

    // vector<int>start={0,5,15};
    // vector<int>end={30,10,20};

    vector<int>start={2,6,9};
    vector<int>end={4,10,12};

    // brute soln
    cout<<brute_getMinimumRooms(start,end)<<endl;

    // optimal soln
    cout<<optimal_getMinimumRooms(start,end);
}