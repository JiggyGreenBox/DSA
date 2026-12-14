
/*
each event is 
struct Event {
    int start;
    int end;
    int value;
}

each event
    attend
    skip

once event is attended
    the next has to be strictly greater than current end time

dp[i][k]
    k is remaining events
    i is current index

transition
    dp[i][k]
        pick
            attend so reduce k by 1
            find next valid index
            pick = value + dp[next][k-1]
        skip            
            dp[i+1][k]

        return max(pick, skip)

base cases
    dp[*][0] = 0
    dp[n][k] = 0
*/