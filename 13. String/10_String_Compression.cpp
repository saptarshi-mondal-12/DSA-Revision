/* Q. String Compression 

Given an array of characters chars, compress it using the following algorithm:

Begin with an empty string s. For each group of consecutive repeating characters in chars:

If the group's length is 1, append the character to s.
Otherwise, append the character followed by the group's length.

The compressed string s should not be returned separately, but instead, be stored in the input character array chars. Note that group lengths that are 10 or longer will be split into multiple characters in chars.

After you are done modifying the input array, return the new length of the array.

You must write an algorithm that uses only constant extra space.

Note: The characters in the array beyond the returned length do not matter and should be ignored.

 
Input: chars = ["a","a","b","b","c","c","c"]
Output: 6
Explanation: The groups are "aa", "bb", and "ccc". This compresses to "a2b2c3".
After modifying the input array in-place, the first 6 characters of chars should be ["a","2","b","2","c","3"].


Input: chars = ["a"]
Output: 1
Explanation: The only group is "a", which remains uncompressed since it is a single character.
After modifying the input array in-place, the first character of chars should be ["a"].


Input: chars = ["a","b","b","b","b","b","b","b","b","b","b","b","b"]
Output: 4
Explanation: The groups are "a" and "bbbbbbbbbbbb". This compresses to "ab12".
After modifying the input array in-place, the first 4 characters of chars should be ["a","b","1","2"].

*/

class Solution {
public:
    int compress(vector<char>& chars) {
        /* Using two pointers: one to traverse and count consecutive repeating characters, and another to write the compressed result in-place.
        For each group, write the character followed by its frequency (if greater than 1), ensuring O(n) time and O(1) auxiliary space.
        */
        int n = chars.size();
        int i = 0;
        int write = 0;
        while(i < n){
            char ch = chars[i];
            int count = 0;
            // Count consecutive occurrences
            while(i < n && chars[i] == ch){
                i++;
                count++;
            }
            // Write the character
            chars[write] = ch;
            write++;

            // Write frequency if greater than 1
            if (count > 1) {
                string freq = to_string(count);

                for (char digit : freq) {
                    chars[write] = digit;
                    write++;
                }
            }
        }
        return write;





        // Not optimal soln ----------------------------------------
        // Time complexity: O(n) 
        // Space complexity: O(n)
        // int n = chars.size();
        // vector<pair<char, int>>v;
        // for(int i=0;i<n;i++){
        //     char ch = chars[i];
        //     if(v.size() > 0 && v.back().first == ch){
        //         v.back().second++;
        //     }else{
        //         v.push_back({ch,1});
        //     }
        // }
        // int index = 0;
        // for (auto it : v) {
        //     char ch = it.first;
        //     string freq = to_string(it.second);
        //     chars[index++] = ch;
        //     if (it.second > 1) {
        //         for (char digit : freq) {
        //             chars[index++] = digit;
        //         }
        //     }
        // }
        // return index;
    }
};