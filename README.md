# CS-300-Module-Eight-Journal-README

The main problem we were trying to solve in this course was creating a course advising program that allows users to search through courses and see the prerequisites for a specific course. The program also needed to load course information from a CSV file, display all courses in alphanumeric order, and make sure users received helpful messages if they entered an invalid menu option or searched for a course that was not in the list. The goal was to create a program that was easy to use while also being efficient as the amount of course data grows.

How did you approach the problem? Consider why data structures are important to understand.

I approached this project by first looking at what the program needed to do before deciding which data structure would work best. We compared vectors, hash tables, and binary search trees to see which one would perform better for searching and displaying course information.

This project helped me understand why data structures are so important. Different data structures solve problems in different ways, and choosing the right one can make a big difference in how fast and efficient a program is. Even though all three could solve the problem, I found that the binary search tree was the best choice because it could search for courses efficiently while also displaying them in alphanumeric order without needing to sort them every time.

How did you overcome any roadblocks you encountered while going through the activities or project?

One of the biggest challenges was making sure the program handled different situations correctly. I had to make sure users couldn't search for courses before loading the file and that the program displayed clear messages if they entered an invalid menu option or searched for a course that didn't exist.

I also spent time making sure the CSV file loaded correctly and that prerequisites were stored with the correct course. Testing different inputs helped me catch small mistakes and improve the program until everything worked the way it was supposed to.

How has your work on this project expanded your approach to designing software and developing programs?

This project changed the way I think about writing programs. Before this course, I mostly focused on getting the program to work. Now I spend more time thinking about how the program is designed before I start coding.

I also learned that it's important to think about efficiency and how the program will perform as more data is added. Instead of only asking, "Does it work?" I now also ask, "Is this the best way to solve the problem?" I think this mindset will help me build better software in future projects.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

This project has definitely improved the way I write code. I now try to organize my programs into smaller functions instead of putting everything inside main(). I also use more meaningful variable names and add comments throughout my code so it's easier to understand later.

Another thing I learned is the importance of handling errors and invalid input. Making sure the program can respond to unexpected situations without crashing makes it much more reliable. Going forward, I want to continue writing code that is organized, easy to read, and easy to update if new features need to be added in the future.
