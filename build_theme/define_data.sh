#!/usr/bin/bash

declare -A tasks
export tasks=(
[syntaxnet]=app_grammarscope_syntaxnet
[udpipe]=app_grammarscope_udpipe
[linpipe]=app_grammarscope_linpipe
[corenlp]=app_grammarscope_corenlp
)

export apps="${!tasks[@]}"
