## COS119-O Project and Portfolio I: Computer Science

- **Richard Luna**
- **November 30, 2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- `clear`: Clear the Screen
- `pwd`: Print the "Working Directory"
- `ls`: List files and folders
- `ls -a`: List files and folders, including invisible files
- `ls -lah`: List all files and folders, in human readable form
- `cd foldername`: Change directory
- `cd /`: Change directory, go to root directory
- `cd ~`: Change directory and go to user home directory
- `cd ..`: Change directory, go up one folder level
- `cd ../..`: Change directory, go up two folder levels
- `cd ~/Desktop`: Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

The folder's path appeared, and pressing Enter changed the terminal's working directory to that folder.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

- **Local version control** stores file versions on my own computer.
- **Centralized version control** stores the shared version history on one central server that collaborators connect to.
- **Distributed version control** gives each collaborator a local repository with the project's history, allowing them to commit offline and synchronize changes later.

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- `git clone <url>`: Clone a repository
- `git config --global user.name "Your Name"`: Set-up a global user name
- `git config --global user.email "you@example.com"`: Set-up a global email address (to match my GitHub account email)
- `git status`: Shows the current state of your directory and staging area
- `git add <file>`: Add modified files to the next commit (`git add .` adds everything)
- `git commit -m "message"`: Make a commit with a new message
- `git log`: Show my commit history
- `git help`: Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

First I copy the repository's HTTPS URL from GitHub's Code menu, then I run `git clone <URL>` in my terminal. If authentication is requested, I use Git Credential Manager or a personal access token instead of my GitHub password.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
  A `.gitignore` file tells Git which untracked files and folders to ignore. It does not stop tracking files that were already committed.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
  `.DS_Store` is a macOS file that stores folder display preferences. I'd ignore it because those preferences are specific to my computer and unnecessary for the project.

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
  I'd also ignore `*.log`, because generated log files contain temporary runtime information and can clutter the repository.

<br>

# Reference Links

The resource that helped me most this week was GitHub's documentation. It explained how to connect to a repository using HTTPS and clarified how authentication works. The step-by-step examples made it easier to understand the commands and apply them to my own project.

**Terminal Commands**  
[The Linux command line for beginners (Ubuntu)](https://ubuntu.com/tutorials/command-line-for-beginners)

**Three Types of Version Control**  
[Pro Git: About Version Control](https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control)

**Git Commands**  
[Git Reference](https://git-scm.com/docs)  
[GitHub Git Cheat Sheet](https://education.github.com/git-cheat-sheet-education.pdf)

**Connecting to GitHub using Terminal**  
[About remote repositories (GitHub Docs)](https://docs.github.com/en/get-started/git-basics/about-remote-repositories)

**Using .gitignore and Why it's Important**  
[gitignore Documentation](https://git-scm.com/docs/gitignore)  
[Ignoring files (GitHub Docs)](https://docs.github.com/en/get-started/git-basics/ignoring-files)
