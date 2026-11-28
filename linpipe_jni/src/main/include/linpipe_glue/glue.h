/* Copyright 2026
 * Bernard Bou
 * 1313ou@gmail.com */

#ifndef IFACE_H_H
#define IFACE_H_H

#include <string>
#include <map>
#include <vector>

typedef std::map<std::string, std::string> token_t;
typedef std::vector<token_t> sentence_t;

// opaque interface

long
linpipe_load_h(const char* model);

void
linpipe_unload_h(long handle);

int
linpipe_version();


void
linpipe_parse_h(long handle, const std::string& text, sentence_t& parsed_sentence);

void
linpipe_parse_h(long handle, const std::vector<std::string>& texts, std::vector<sentence_t>& parsed_sentences);

#endif
