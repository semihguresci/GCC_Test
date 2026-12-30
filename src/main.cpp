#include <iostream>

#if defined(__linux__) || defined(__APPLE__)
#  include <sys/utsname.h>
#endif

int main()
{
#ifdef _WIN32
  std::cout << "Platform: Windows\n";
#elif defined(__linux__) || defined(__APPLE__)
  utsname info{};
  if (uname(&info) == 0)
  {
    std::cout << info.sysname << ' ' << info.nodename << ' ' << info.release << ' ' << info.version << ' '
              << info.machine << '\n';
  }
#else
  std::cout << "Platform: Unknown\n";
#endif

  std::cout << "C++ Compiler Version: ";

#ifdef __clang__
  std::cout << __clang_version__ << " (Clang)" << '\n';
#elif defined(__GNUC__) || defined(__GNUG__)
  std::cout << __VERSION__ << " (GCC)" << '\n';
#elif defined(_MSC_VER)
  std::cout << _MSC_VER << " (MSVC)" << '\n';
#else
  std::cout << "Unknown Compiler" << '\n';
#endif

  std::cout << "Hello, World with C++23!" << '\n';
  return 0;
}
