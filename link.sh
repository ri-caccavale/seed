#!/bin/bash

if [ "$EUID" -ne 0 ]
  then echo "Please run as root"
  exit
fi

ln -s eclipseclp/lib/x86_64_linux/libgmp.so.3.3.3 /usr/lib/libgmp.so.3
