def seatKnights(n: int, friends: list[list[bool]]) -> list[int]:
    """Parameters: n ----> Number of knights (n > 2),friends : n x n----> friendship matrix."""
    if n <= 2:
        return [] # constraint:checking n > 2 knights
    
    # constraint:checking if each knight has at least n/2 friends and the friendship is mutual
    for i in range(n):
        friend_count = 0
        for j in range(n):
            if i != j and friends[i][j] and friends[j][i]:
                friend_count += 1
        if friend_count < n / 2:
            return []

    START = 0 # Choose knight 0 as the starting knight
    
    TOTAL_MASKS = 1 << n # Calculate all possible subsets of knights

    FULL = TOTAL_MASKS - 1 # Mask containing all knights
    
    # Create the DP table
    dp = []
    for i in range(TOTAL_MASKS):
        row = []
        for j in range(n):
            row.append(None)  # None means the state is impossible 
        dp.append(row)                 

    dp[1][START] = -1  # the Base case no previous knight for the starting knight(which knight 0)

    # Fill the DP table (Bottom-up) considering only the masks containing knight 0.
    for mask in range(1, TOTAL_MASKS, 2):
        for last in range(n):
            
            if dp[mask][last] is None:
                continue # Skip impossible states 
            
            for nxt in range(1, n):
                not_visited = (mask & (1 << nxt)) == 0 # ensure nxt is not already in the current subset
                are_friends = friends[last][nxt] # check if the last knight and nxt knight are friends

                if not_visited and are_friends:
                    new_mask = mask | (1 << nxt) # Add nxt to the visited knights
                    
                    if dp[new_mask][nxt] is None:
                        dp[new_mask][nxt] = last # Save the state if it has not been reached before

    # The last knight must be friends with knight 0.
    end = -1
    for last in range(1, n):
        if dp[FULL][last] is not None and friends[last][START]:
            end = last
            break   
    # No valid circular seating was found
    if end == -1:
        return []
    # Reconstruct the seating
    seating = []
    mask = FULL
    current = end
    
    while current != START:
        
        seating.append(current) # Add the current knight

        previous = dp[mask][current] # Find the previous knight

        mask ^= 1 << current # Remove the current knight from the mask

        current = previous # Move to the previous knight
 
    seating.append(START) # add the starting knight 0
    # Reverse to get the final order note: i add it applying backtracking to get the order of knights in the circular seating arrangement but it doesn't matter as they are sitting in a circle so the order can be reversed and still be valid    
    seating.reverse() 

    return seating


if __name__ == "__main__":
    n = int(input("Enter number of knights (n > 2): "))
    print(f"Enter the {n}x{n} friendship matrix (0 or 1 separated by spaces):")

    friends = []
    for i in range(n):
        row = list(map(int, input(f"Row {i}: ").split()))
        friends.append(row)

    seating = seatKnights(n, friends)

    print("\nOutput:")
    if seating:
        circle = seating + [seating[0]] # show the circular seating arrangement by adding the first knight at the end of the list
        print("Seating:", " -> ".join(map(str, circle)))
    else:
        print("No valid seating exists.") 