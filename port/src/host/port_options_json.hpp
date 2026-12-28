#ifndef FEPOR_PORT_OPTIONS_JSON_HPP
#define FEPOR_PORT_OPTIONS_JSON_HPP

#include <string>
#include <utility>
#include <vector>

// the json options.json needs: one flat object of scalars. a scalar is kept as the text it was written with
namespace fepor_options {

using JsonEntries = std::vector<std::pair<std::string, std::string>>;

// false when SOURCE is no such object, ERROR says why
bool json_read(const std::string &SOURCE, JsonEntries &ENTRIES, std::string &ERROR);
// TEXT in quotes
std::string json_string(const std::string &TEXT);
// a json scalar as user text: strings lose their quotes
std::string scalar_text(const std::string &JSON);

}  // namespace fepor_options

#endif
