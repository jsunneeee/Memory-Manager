#!/bin/bash

# do a thing
echo "Hello yourselves"

# let this shell expand aliases
shopt -s expand_aliases

# add something to this shell env.
alias friday="echo -e 'TGIF \U1F973'"
friday
