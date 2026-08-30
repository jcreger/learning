# Contact Book

Command-line contact book written in C. Focuses on learning structs, strings, pointers, and input handling.

## How to Use

The program launches into a command-line menu with 5 selectable options. You can select an option by entering the corresponding number then pressing enter.

1. **Add a Contact:**  
Prompts you to enter the name, phone number, and age of the new contact.
2. **View All Contacts:**  
Displays a list of all the contacts, and their information sorted alphabetically. There is a submenu which will allows you to delete an existing contact or quit. Selecting Delete Contact will prompt you to input their name which accepts fuzzy or exact matching.
3. **Search for a Contact by Name:**  
Opens a search prompt which will accept fuzzy or exact matching. If a contact is found it will display all of its information.
4. **Check Age Statistics:**  
Displays the average, minimum, and maximum ages of all contacts.
5. **Quit:**  
Exits the program.

## Building

Built and tested using GCC.

```powershell
gcc main.c -o main.exe
.\main.exe
```

## Notes

I intended this project to be similar to my previous with only the addition of strings and structs. These were the intended focus and a huge amount of the project revolved around them. However, as my confidence grew to try new things I accumulated a rather large debt of problems. I have decided to stop revising the project at this point and to leave it as is to move on to new things. I am still not satisfied with how I handle `fgets()` as I can easily break it by just typing ^z in the console, and unfortunately I won't touch on this as I learned more on it separately.

### Sorting Strings

In my previous project I used bubble sort to order integers from least to greatest. To implement this with strings it was a rather simple process of using a `<string.h>` function known as `strcmp()`. This would output a 0 if both values were equal, positive if str1 was higher, or negative if str1 was lower. Now this would have been solved at this point as I could just check if the value was > 0. However there is a major problem as `strcmp()` is not case insensitive. What this function actually does is read the ASCII values and uppercase characters are grouped lower than lowercase. Fortunately on Windows `<string.h>` has a solution, `_stricmp()`. Unfortunately this only works on Windows. POSIX systems will need to use `strcasecmp()` found in `<strings.h>` which to my knowledge achieves the same case insensitive comparisons.

### Fuzzy Search

I would like to preface this by saying that I am now aware `strstr()` exists and does basically what I made. At the point of wanting this in the project I had already completed most everything and was becoming fairly familiar with the process of iterating through arrays. `strlen()` is a function which will return the number of characters in a string before the `\0` which will be very important. Okay, so to explain my process let's look at the loops I need. My goal is to search for a part of a name and then return the index of the struct that contains the match. To do this I will need to iterate through the array of structs containing the contacts. I will then need to iterate through each character of the name - the length of the search query. To explain if the name is Jordan and my query is dan, I need to stop when I get to the d in Jordan because I could start to reach information outside of the array and also it's less efficient. The final loop just needs to compare the characters of the name and search to see if they are equal. If they are equal we break and advance the previous loop, if they are equal we continue iterating through the rest of the search query. Upon the values not being equal a bool would get set to false preventing the previous loop from returning the index of the current struct. If every struct is fully iterated through we will return an error as -1 which represents no match. Now looking back I probably would have made some changes to this because we have some design problems. For instance if we have the names Bordon and Jordon searching for don would only return the index of the first match it found rather than continuing and remembering every match. We also run into similar case sensitivity issues like in the string sorting. In the future I might explore this more as I'm sure fuzzy search will be a recurring topic.

### Scanf/Fgets Buffer

My first project using `scanf()` had similar issues due to `scanf()` not reading characters in the stdin buffer that did not match the format specifier. Well as it turns out `fgets()` also has a fun way of functioning. Essentially `scanf()` will put a `'\n'` in the stdin buffer after reading input. This is an issue for `fgets()` because it ends when the new line character is entered, so essentially until I fixed this I would have user input get "eaten". To fix this I learned it's standard practice to move through the buffer using `getchar()` until you either hit `'\n'` or `EOF`. Now `scanf()` still has a pretty big problem in that it keeps the `'\n'` as part of the array when you press enter if it'll fit. Thankfully this can always be resolved by using `strcspn()` to return the index of it and setting it to `\0`. Now in this project I did not account for any of the following, but I have since learned about it so I will go into it briefly. First of all a user can input `^z` in the console which I believe will make the input of `fgets()` NULL. Now this is a problem for if we are going to do anything with the array as the array basically doesn't exist, so we need to check for this and prevent any further actions. Another thing to lookout for is the fact that if you set a character limit of let's say 32, and you input more than 32 characters the extra characters will be put into the stdin buffer kind of like `scanf()`. These will need to be cleaned in the same manner with `getchar()` in a while loop. I am not sure what happens when you input exactly 32 characters with the `\n` or `\0` `fgets()` adds as I didn't experiment this scenario. However I wouldn't be surprised if the `\n` gets automatically chopped and the limit is actually 31 or something special.

### Signed & Unsigned Integers

I hit a pretty nasty full crash using unsigned integers for a size variable. The lesson from the situation was that if a value can be 0 dynamically DO NOT subtract from it as you will instantly overflow the value. This project I thought I would get a bit more cheeky and experiment with other types of integers, and well that just ended up being a bit of a nightmare. After thinking back a bit about the purpose of other types of integers I have begun to realize that outside of arrays you don't really save that much memory. And sometimes you just simply don't need the benefits of unsigned variables to warrant using them. With that being said I'm sure as I get more experience I'll start to become more familiar with when to use u32 vs i32, and other smaller/larger integers. For now my focus will be primarily on arrays if anything.

### Pointers

As I began to use more functions I naturally had to learn about these. To actually make changes to memory in `main()` you need to pass pointers into a function otherwise the changes will be local to the function. Conveniently I was already doing this to an extent as arrays naturally decay into pointers when passed as a function argument. I believe the first issue I had was when I wanted a function to modify the `contactSize`. This one was rather tricky as on top of passing the pointer as an argument, you also need to surround the dereferencing in parenthesis when using ++ due to some priority or sequencing rules in C. `(*contactSize)++`

### Cross-Platform Support

This is the first project where I tried to make sure it runs smoothly on Windows/Linux. I learned about the `#if defined` preprocessor conditional which I can use to quickly check for operating environments. This allowed me to customize the console clearing system call for Windows and POSIX systems. I used it a bit more to dynamically include `<strings.h>` for POSIX and made a case-insensitive string comparison function using either `_stricmp()` for Windows or `strcasecmp()` for POSIX. I'm not really sure if this takes effect on compile or on run because I haven't experimented or looked it up. If I had to guess I'm going to guess it's on compile.

### Functions and Readability

This project was a bit of a wakeup call that even as the person writing code you need to be able to easily understand it. I am not satisfied at all with how this project looks despite finishing it. Since then, I have learned several things which will hopefully help me improve. First of all is the defining of static and extern functions. I have not studied linking, so I am not familiar with it. Currently my understanding is that a static function will not be exported when linking files in C. Whereas an extern function will be exported and is the default state of a function. I believe it is good practice to properly display the intent of a function. Secondly I started doing this, but I believe I should comment the why or how rather than what. In this project I did start to make use of comments but preferably the name of the function itself serves as the what. With this in mind I realized after nearing the end of my project that I include way too much code in `main()`. I should get into the habit of making functions more often as that helps document my code and eliminates the need of comments in `main()` altogether. These functions can also handle something that I lack in all of my design and need to research more, error handling. There were many times in this project that I could have solved issues quickly if I just returned errors in functions that I could read easily. I was not familiar with programming at all until fairly recently and just assumed camelCase was the standard for most languages. After doing some research into C specifically I think I am going to be switching over to `snake_case` going forward as that seems to be the standard. There are some other minor things like using `const` when inputting function parameters to show inputs that aren't changed. Using `#define` instead of `const` for variables when having static values for things like `DELAY`. Overall it's a lot to change at once, but I will try to make an effort.
