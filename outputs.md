## Part (c): Without synchronization

```
=== Smart Parking System WITHOUT Synchronization ===
Parking spaces: 5 | Vehicles: 12

Vehicle 9 arrives
Vehicle 5 arrives
Vehicle 1 arrives
!! DOUBLE BOOKING: slot 1 given to vehicle 9 but vehicle 5 is there
Vehicle 11 arrives
Vehicle 9 PARKED in slot 1 | slots [9 -- -- -- --] | available = 4
Vehicle 5 PARKED in slot 1 | slots [9 -- -- -- --] | available = 4
Vehicle 1 PARKED in slot 2 | slots [9 1 -- -- --] | available = 3
!! DOUBLE BOOKING: slot 2 given to vehicle 11 but vehicle 1 is there
Vehicle 11 PARKED in slot 2 | slots [9 11 -- -- --] | available = 2
Vehicle 3 arrives
Vehicle 7 arrives
Vehicle 3 PARKED in slot 3 | slots [9 11 3 -- --] | available = 1
Vehicle 8 arrives
Vehicle 12 arrives
Vehicle 7 PARKED in slot 4 | slots [9 11 3 7 --] | available = 0
!! DOUBLE BOOKING: slot 4 given to vehicle 8 but vehicle 7 is there
Vehicle 12 finds the car park FULL -> waiting
Vehicle 8 PARKED in slot 4 | slots [9 11 3 8 --] | available = -1
Vehicle 6 arrives
Vehicle 6 finds the car park FULL -> waiting
Vehicle 2 arrives
Vehicle 2 finds the car park FULL -> waiting
Vehicle 10 arrives
Vehicle 10 finds the car park FULL -> waiting
Vehicle 4 arrives
Vehicle 4 finds the car park FULL -> waiting
Vehicle 5 LEAVES slot 1 | slots [-- 11 3 8 --] | available = 0
Vehicle 8 LEAVES slot 4 | slots [-- 11 3 -- --] | available = 1
!! DOUBLE BOOKING: slot 1 given to vehicle 10 but vehicle 2 is there
!! DOUBLE BOOKING: slot 1 given to vehicle 4 but vehicle 2 is there
!! DOUBLE BOOKING: slot 1 given to vehicle 6 but vehicle 2 is there
!! DOUBLE BOOKING: slot 1 given to vehicle 12 but vehicle 2 is there
Vehicle 6 PARKED in slot 1 | slots [10 11 3 -- --] | available = 0
Vehicle 12 PARKED in slot 1 | slots [10 11 3 -- --] | available = 0
Vehicle 10 PARKED in slot 1 | slots [10 11 3 -- --] | available = 0
Vehicle 4 PARKED in slot 1 | slots [10 11 3 -- --] | available = 0
Vehicle 2 PARKED in slot 1 | slots [10 11 3 -- --] | available = 0
Vehicle 9 LEAVES slot 1 | slots [-- 11 3 -- --] | available = 1
Vehicle 1 LEAVES slot 2 | slots [-- -- -- -- --] | available = 2
Vehicle 3 LEAVES slot 3 | slots [-- -- -- -- --] | available = 2
Vehicle 11 LEAVES slot 2 | slots [-- -- -- -- --] | available = 3
Vehicle 7 LEAVES slot 4 | slots [-- -- -- -- --] | available = 4
Vehicle 4 LEAVES slot 1 | slots [-- -- -- -- --] | available = 5
Vehicle 2 LEAVES slot 1 | slots [-- -- -- -- --] | available = 6
Vehicle 6 LEAVES slot 1 | slots [-- -- -- -- --] | available = 6
Vehicle 12 LEAVES slot 1 | slots [-- -- -- -- --] | available = 6
Vehicle 10 LEAVES slot 1 | slots [-- -- -- -- --] | available = 7

=== SUMMARY ===
Double bookings        : 7 (expected 0)
Max spaces in use      : 10 (limit 5)
Final available counter: 7 (expected 5)

RESULT: FAIL - concurrency problems found
```

## Part (d): With synchronization

```
=== Smart Parking System WITH Synchronization (Semaphores) ===
Parking spaces: 5 | Vehicles: 12

Vehicle 11 arrives
Vehicle 11 PARKED in slot 1 | slots [11 -- -- -- --] | available = 4Vehicle 1 arrives

Vehicle 4 arrives
Vehicle 6 arrives
Vehicle 1 PARKED in slot 2 | slots [11 1 -- -- --] | available = 3
Vehicle 12 arrives
Vehicle 3 arrives
Vehicle 3 finds the car park FULL -> waiting
Vehicle 6 PARKED in slot 3 | slots [11 1 6 -- --] | available = 2
Vehicle 2 arrives
Vehicle 2 finds the car park FULL -> waiting
Vehicle 5 arrives
Vehicle 5 finds the car park FULL -> waiting
Vehicle 4 PARKED in slot 4 | slots [11 1 6 4 --] | available = 1
Vehicle 10 arrives
Vehicle 10 finds the car park FULL -> waiting
Vehicle 7 arrives
Vehicle 7 finds the car park FULL -> waiting
Vehicle 9 arrives
Vehicle 9 finds the car park FULL -> waiting
Vehicle 12 PARKED in slot 5 | slots [11 1 6 4 12] | available = 0
Vehicle 8 arrives
Vehicle 8 finds the car park FULL -> waiting
Vehicle 1 LEAVES slot 2 | slots [11 -- 6 4 12] | available = 1
Vehicle 3 PARKED in slot 2 | slots [11 3 6 4 12] | available = 0
Vehicle 11 LEAVES slot 1 | slots [-- 3 6 4 12] | available = 1
Vehicle 2 PARKED in slot 1 | slots [2 3 6 4 12] | available = 0
Vehicle 4 LEAVES slot 4 | slots [2 3 6 -- 12] | available = 1
Vehicle 6 LEAVES slot 3 | slots [2 3 -- -- 12] | available = 2
Vehicle 10 PARKED in slot 3 | slots [2 3 10 -- 12] | available = 1
Vehicle 5 PARKED in slot 4 | slots [2 3 10 5 12] | available = 0
Vehicle 12 LEAVES slot 5 | slots [2 3 10 5 --] | available = 1
Vehicle 3 LEAVES slot 2 | slots [2 -- 10 5 --] | available = 2
Vehicle 7 PARKED in slot 2 | slots [2 7 10 5 --] | available = 1
Vehicle 9 PARKED in slot 5 | slots [2 7 10 5 9] | available = 0
Vehicle 2 LEAVES slot 1 | slots [-- 7 10 5 9] | available = 1
Vehicle 8 PARKED in slot 1 | slots [8 7 10 5 9] | available = 0
Vehicle 10 LEAVES slot 3 | slots [8 7 -- 5 9] | available = 1
Vehicle 5 LEAVES slot 4 | slots [8 7 -- -- 9] | available = 2
Vehicle 9 LEAVES slot 5 | slots [8 7 -- -- --] | available = 3
Vehicle 8 LEAVES slot 1 | slots [-- 7 -- -- --] | available = 4
Vehicle 7 LEAVES slot 2 | slots [-- -- -- -- --] | available = 5

=== SUMMARY ===
Double bookings        : 0 (expected 0)
Max spaces in use      : 5 (limit 5)
Final available counter: 5 (expected 5)

RESULT: PASS - no concurrency problems
```
