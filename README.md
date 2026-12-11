# repoweb

A small command-line program that determines the remote URL of the current local Git repository and opens the repository page in a web browser.

## Requirements

- Git
- A C++17-compatible compiler, such as `g++` or `clang++`
- Internet access to open the repository page

## Usage

Change to the top level of a local Git repository—that is, the directory containing `.git`—and then run:

```sh
repoweb
```

The program reads the URL from `.git/config`, removes the `.git` suffix, and opens the resulting URL in your browser.

## Installation

1. Compile the source file in the project directory:

   ```sh
   clang++ -std=c++17 repoweb.cpp -o repoweb
   ```

   Alternatively, you can use `g++`:

   ```sh
   g++ -std=c++17 repoweb.cpp -o repoweb
   ```

2. To run `repoweb` from anywhere, the directory containing the executable must be included in the `PATH` environment variable.

### macOS and Linux

Copy the executable into a local applications directory:

```sh
mkdir -p ~/.local/bin
cp repoweb ~/.local/bin/repoweb
chmod +x ~/.local/bin/repoweb
```

Then add the directory to `PATH`. For `zsh`, the default shell on macOS, add this line to `~/.zshrc`:

```sh
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

For Bash, add the same entry to `~/.bashrc` and reload the file:

```sh
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

Verify the installation with:

```sh
which repoweb
```

The command should display the path to `~/.local/bin/repoweb`. You can then run `repoweb` directly from inside a Git repository.

### Windows

Compile the program with a C++17-compatible compiler and copy `repoweb.exe` to a dedicated directory, for example `C:\Users\<Name>\bin`.

Add this directory to the user `Path` variable through **System Properties → Advanced System Settings → Environment Variables**. Then open a new terminal and verify the installation with:

```powershell
Get-Command repoweb
```

## Browser selection on macOS

By default, macOS uses Google Chrome through the following command:

```sh
open -a "Google Chrome" "<Repository-URL>"
```

To use another browser, change the `open -a` command in the `open_git_repo_in_web` function in `repoweb.cpp`. Alternatively, remove the explicit browser selection and use `open "<Repository-URL>"`; macOS will then open the URL in its configured default browser.
