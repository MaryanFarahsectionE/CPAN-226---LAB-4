Sequential time was 25 seconds. Multithreaded time was 5 seconds. That is an 80% reduction.
The only code change was replacing the direct call to handle_client with pthread_create.
Each client gets its own thread. pthread_detach cleans it up when done.
The sleep did not change. The sequential server stacks all sleeps one after another. 
The threaded server runs them all at the same time so only 5 seconds pass.
10 requests sequential would take 50 seconds. 10 requests threaded would still take 5 seconds.
At 1000 requests the server would run out of threads and memory.A thread pool would solve that.
Multithreading works here because the server spends most of its time waiting. 
Running that wait in parallel cuts total time from the sum of all requests down to the length of one.
