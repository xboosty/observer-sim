#!/usr/bin/env python3
import subprocess
import sys

def main():
  exe = "./build/observer_sim_harness"
  r = subprocess.call([exe])
  sys.exit(r)

if __name__ == "__main__":
  main()
