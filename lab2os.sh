#!/bin/sh

trap "peer" SIGINT
count=0
terminals=""
users=""
prer()
{ count=`expr $count + 1`
  if test $count -eq 5
      then 
      echo
      echo "Имена терминалов, на которые посылалась почта:"
      echo "$terminals" 
      exit 0
  fi
}
if test -f /tmp/who
    then
    rm -f /tmp/who
fi
who > /tmp/who
while read user terminal rest
    do
    if ! echo "$users" | grep -qx "$user" 
        then
        echo "Test" | mail -s "Test" "$user"
        users="$users$user"$'\n'
        terminals="$terminals$terminal"$'\n'
    fi
    done < /tmp/who

rm /tmp/who
sleep 1
sleep 1
sleep 1
sleep 1
sleep 1
sleep 1
sleep 1