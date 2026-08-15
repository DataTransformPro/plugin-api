#ifndef DTP_FILEREPORT_H
#define DTP_FILEREPORT_H

#include <map>
#include <string>
#include <vector>

struct FileReport {
  std::string path;
  unsigned rows;
  unsigned columns;

  std::vector<std::map<std::string, std::string>> data;
};

#endif // DTP_FILEREPORT_H
