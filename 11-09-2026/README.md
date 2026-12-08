# Experiment 7 — Users, Groups, and File Permissions

Lab date **11-09-2026** · Submission **25-09-2026**

## Aim

Create a Linux user and group, assign supplementary group membership, and use file ownership and permissions to control access.

## Requirements

A Linux lab VM and an account with `sudo` privileges. Run the commands in a fresh practice directory where `shared.txt` is unused and use account and group names that are available on the VM.

## Procedure

1. Create the group and a user with a home directory. Add the user to the supplementary group and inspect the membership.

   ```sh
   sudo groupadd oslab
   sudo useradd -m osstudent
   sudo usermod -aG oslab osstudent
   id osstudent
   getent group oslab
   ```

2. Create a practice file. Assign its owner and group, then grant read and write access to the owner and read access to the group.

   ```sh
   touch shared.txt
   sudo chown osstudent:oslab shared.txt
   sudo chmod 640 shared.txt
   ls -l shared.txt
   ```

3. Change the group permissions symbolically and inspect the result.

   ```sh
   sudo chmod g+w shared.txt
   ls -l shared.txt
   ```

## Result

The membership output includes `oslab` for `osstudent`. The file listing shows owner `osstudent` and group `oslab`. The mode changes from `-rw-r-----` to `-rw-rw----` after granting group write access.
