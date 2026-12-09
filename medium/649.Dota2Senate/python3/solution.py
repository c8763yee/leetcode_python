class Solution:
    def predictPartyVictory(self, senate: str) -> str:
        dequeR = deque([])
        dequeD = deque([])
        n = len(senate)
        for i, e in enumerate(senate):
            if e == 'R':
                dequeR.append(i)
            else:
                dequeD.append(i)
        while(dequeR and dequeD):
            r_top = dequeR.popleft()
            d_top = dequeD.popleft()
            if r_top < d_top:
                dequeR.append(r_top+n)
            else:
                dequeD.append(d_top+n)
        
        return "Radiant" if len(dequeR) != 0 else "Dire"
