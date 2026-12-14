#include "Planner.h"

static void go(Yard &yard, MoveList &plan, int from, int to)
{
    yard.move(from, to);
    plan.add(from, to);
}

// ---------------------------------------------------------------- Rookie (GIVEN)

static int sidingWithRoom(const Yard &yard, int except)
{
    for (int s = 1; s <= yard.getNumSidings(); ++s)
        if (s != except && yard.getSiding(s).size() < yard.getSidingCapacity())
            return s;
    return 0;
}

void planRookie(const Yard &start, MoveList &plan)
{
    Yard yard = start;

    while (!yard.getArrival().isEmpty())
        go(yard, plan, TRACK_A, sidingWithRoom(yard, 0));

    while (!yard.isAssembled())
    {
        int next = yard.nextWagon();
        int home = 0;
        for (int s = 1; s <= yard.getNumSidings() && home == 0; ++s)
            if (yard.getSiding(s).indexOf(next) != -1)
                home = s;

        int above = yard.getSiding(home).size() - 1 - yard.getSiding(home).indexOf(next);
        for (int i = 0; i < above; ++i)
            go(yard, plan, home, sidingWithRoom(yard, home));
        go(yard, plan, home, TRACK_D);
    }
}

// ---------------------------------------------------------------- Greedy (YOU)

static int greedySiding(const Yard &yard, int wagon, int except)
{
    int bestGood = 0;
    int bestGoodTop = 1000000;
    int bestBad = 0;
    int bestBadTop = -1;

    for (int i = 1; i <= yard.getNumSidings(); ++i)
    {
        if (i != except && yard.getSiding(i).size() < yard.getSidingCapacity())
        {
            int top = 1000000;
            if (!yard.getSiding(i).isEmpty())
                yard.getSiding(i).peek(top);

            if (top > wagon)
            {
                if (top < bestGoodTop || bestGood == 0)
                {
                    bestGoodTop = top;
                    bestGood = i;
                }
            }
            else
            {
                if (top > bestBadTop)
                {
                    bestBadTop = top;
                    bestBad = i;
                }
            }
        }
    }
    return bestGood != 0 ? bestGood : bestBad;
}

void planGreedy(const Yard &start, MoveList &plan)
{
    Yard yard = start;
    while (!yard.isAssembled())
    {
        int next = yard.nextWagon();
        int cmp = 0;
        bool done = false;

        if (!yard.getArrival().isEmpty() && yard.getArrival().peek(cmp) && cmp == next)
        {
            go(yard, plan, TRACK_A, TRACK_D);
            done = true;
        }

        for (int i = 1; i <= yard.getNumSidings() && !done; ++i)
        {
            if (yard.getSiding(i).peek(cmp) && cmp == next)
            {
                go(yard, plan, i, TRACK_D);
                done = true;
            }
        }

        if (!done)
        {
            int from = 0;
            if (yard.getArrival().indexOf(next) != -1)
            {
                from = TRACK_A;
            }
            else
            {
                for (int i = 1; i <= yard.getNumSidings() && from == 0; ++i)
                {
                    if (yard.getSiding(i).indexOf(next) != -1)
                        from = i;
                }
            }

            int w = 0;
            yard.movable(from, w);
            int target = greedySiding(yard, w, from);
            go(yard, plan, from, target);
        }
    }
}

// ---------------------------------------------------------------- Custom Planner (Section 6.3)

// A) LONG HAUL İÇİN K-YOLLU / ORTANCA BÖLMELİ HIZLI SIRALAYICI (O(n log n) hamle)
// src yan hattının en üstündeki 'count' adet vagonun (değerleri [low..high] aralığında)
// boş yan hatlar yardımıyla sıralı olarak D'ye gönderilmesini sağlar.
static void quickSortStackToD(Yard &yard, MoveList *plan, int src, int count)
{
    if (count <= 0)
        return;

    int k = yard.getNumSidings();

    // Boş yan hatları bul (src hariç)
    int freeS[16];
    int freeCnt = 0;
    for (int s = 1; s <= k && freeCnt < 16; ++s)
    {
        if (s != src && yard.getSiding(s).isEmpty())
            freeS[freeCnt++] = s;
    }

    // src yığınının en üstündeki 'count' elemanın gerçek min ve max değerini bul
    int sz = yard.getSiding(src).size();
    int minVal = 1000000000;
    int maxVal = -1;
    for (int i = sz - count; i < sz; ++i)
    {
        int val = yard.getSiding(src).get(i);
        if (val < minVal)
            minVal = val;
        if (val > maxVal)
            maxVal = val;
    }

    // Küçük bloklarda (count <= 6) iki hat arasında doğrudan ayıkla
    if (count <= 6)
    {
        int buf = (freeCnt > 0) ? freeS[0] : (src == 1 ? 2 : 1);
        while (yard.nextWagon() <= maxVal && !yard.isAssembled())
        {
            int next = yard.nextWagon();
            int top = 0;
            if (yard.getSiding(src).peek(top) && top == next)
            {
                yard.move(src, TRACK_D);
                if (plan)
                    plan->add(src, TRACK_D);
            }
            else if (yard.getSiding(buf).peek(top) && top == next)
            {
                yard.move(buf, TRACK_D);
                if (plan)
                    plan->add(buf, TRACK_D);
            }
            else if (yard.getSiding(src).indexOf(next) != -1)
            {
                yard.move(src, buf);
                if (plan)
                    plan->add(src, buf);
            }
            else
            {
                yard.move(buf, src);
                if (plan)
                    plan->add(buf, src);
            }
        }
        return;
    }

    // 0 veya 1 boş hat kaldığında (freeCnt <= 1) geçici tepe (scratch) kullanarak 2'ye böl
    if (freeCnt <= 1)
    {
        int lowDest = (freeCnt == 1) ? freeS[0] : (src == 1 ? 2 : 1);
        int highScratch = 0;
        for (int s = 1; s <= k; ++s)
        {
            if (s != src && s != lowDest)
            {
                highScratch = s;
                break;
            }
        }

        int mid = minVal + (maxVal - minVal) / 2;
        int lowCnt = 0;
        int highCnt = 0;

        for (int i = 0; i < count; ++i)
        {
            int w = 0;
            yard.getSiding(src).peek(w);
            if (w <= mid)
            {
                yard.move(src, lowDest);
                if (plan)
                    plan->add(src, lowDest);
                lowCnt++;
            }
            else
            {
                yard.move(src, highScratch);
                if (plan)
                    plan->add(src, highScratch);
                highCnt++;
            }
        }

        // Büyük yarıyı (highCnt) tekrar src üzerine geri al
        for (int i = 0; i < highCnt; ++i)
        {
            yard.move(highScratch, src);
            if (plan)
                plan->add(highScratch, src);
        }

        quickSortStackToD(yard, plan, lowDest, lowCnt);
        quickSortStackToD(yard, plan, src, highCnt);
        return;
    }

    // freeCnt >= 2 ise eldeki tüm boş hatlara eşit böl
    int buckets = freeCnt;
    if (buckets > count)
        buckets = count;

    int span = maxVal - minVal + 1;
    int step = (span + buckets - 1) / buckets;
    if (step < 1)
        step = 1;

    int bucketCounts[16] = {0};
    for (int i = 0; i < count; ++i)
    {
        int w = 0;
        yard.getSiding(src).peek(w);
        int idx = (w - minVal) / step;
        if (idx < 0)
            idx = 0;
        if (idx >= buckets)
            idx = buckets - 1;
        yard.move(src, freeS[idx]);
        if (plan)
            plan->add(src, freeS[idx]);
        bucketCounts[idx]++;
    }

    for (int b = 0; b < buckets; ++b)
    {
        if (bucketCounts[b] > 0)
        {
            quickSortStackToD(yard, plan, freeS[b], bucketCounts[b]);
        }
    }
}


static int planLongHaulDivide(const Yard &start, MoveList *outPlan)
{
    Yard yard = start;
    int n = yard.getTrainSize();
    int k = yard.getNumSidings();

    if (k < 3 || yard.getSidingCapacity() < n || n < 50)
        return -1;

    int buckets = k - 1; // k'ıncı yan hat boş kalır
    int step = (n + buckets - 1) / buckets;
    int counts[16] = {0};

    // 1. A'daki tüm vagonları k-1 yan hatta dağıt
    while (!yard.getArrival().isEmpty())
    {
        int w = 0;
        yard.getArrival().peek(w);
        if (w == yard.nextWagon())
        {
            if (yard.move(TRACK_A, TRACK_D) != MOVE_OK)
                return -1;
            if (outPlan)
                outPlan->add(TRACK_A, TRACK_D);
        }
        else
        {
            int target = (w - 1) / step + 1;
            if (target > buckets)
                target = buckets;
            if (yard.move(TRACK_A, target) != MOVE_OK)
                return -1;
            if (outPlan)
                outPlan->add(TRACK_A, target);
            counts[target]++;
        }
    }

    // 2. Her kovayı küçükten büyüğe böl-parçala-sırala ile D'ye gönder
    for (int b = 1; b <= buckets; ++b)
    {
        int low = (b - 1) * step + 1;
        int high = b * step;
        if (high > n)
            high = n;
        if (low < yard.nextWagon())
            low = yard.nextWagon();
        if (counts[b] > 0 && low <= high)
        {
            quickSortStackToD(yard, outPlan, b, counts[b]);
        }
    }

    return yard.isAssembled() ? yard.getMoves() : -1;
}

// B) MAIN LINE İÇİN LOOKAHEAD (2-ADIM İLERİ BAKIŞ) + DİNAMİK YAN HAT SKORLAYICI

struct MainParams
{
    int loopMargin;          // L'ye alınacak vagon için next + loopMargin sınırı
    int loopReserve;         // L kapasitesinde acil durum için bırakılacak boş yer
    int urgentWindow;        // Üstü kapatılmaması gereken acil vagon penceresi (next .. next + urgentWindow)
    int urgentBlockPenalty;  // İçinde acil vagon bulunan hattı kapatma cezası
    int badTopWeight;        // Kötü adayda tepe vagon ağırlığı
    int badSizeWeight;       // Kötü adayda yığın boyutu cezası
    bool allowLoopFromSiding;
    bool chainToLoop;
};

static bool sidingHasUrgent(const Yard &yard, int s, int next, int window)
{
    int sz = yard.getSiding(s).size();
    for (int i = 0; i < sz; ++i)
    {
        int v = yard.getSiding(s).get(i);
        if (v >= next && v <= next + window)
            return true;
    }
    return false;
}

static int pickBestSidingFast(const Yard &yard, int wagon, int except, int next, const MainParams &p)
{
    int bestGood = 0;
    int bestGoodScore = 1000000000;
    int bestBad = 0;
    int bestBadScore = -1000000000;
    int cap = yard.getSidingCapacity();

    for (int i = 1; i <= yard.getNumSidings(); ++i)
    {
        if (i == except || yard.getSiding(i).size() >= cap)
            continue;

        int sz = yard.getSiding(i).size();
        int top = 1000000;
        if (sz > 0)
            yard.getSiding(i).peek(top);

        bool hasUrgent = (sz > 0) && sidingHasUrgent(yard, i, next, p.urgentWindow);

        if (top > wagon)
        {
            // İyi yerleştirme: üstteki vagon wagon'dan büyük (terslik oluşmaz)
            // Mümkünse acil vagonların üstünü kapatma, değilse top'a en yakın olanı seç
            int score = (sz == 0)
                            ? 300000 + i
                            : (top - wagon) * 20 + sz * 5 + (hasUrgent ? p.urgentBlockPenalty : 0);
            if (bestGood == 0 || score < bestGoodScore)
            {
                bestGoodScore = score;
                bestGood = i;
            }
        }
        else
        {
            // Kötü yerleştirme: mecbur kalındı; acil vagonları gömme ve en büyük tepeli/en sığ hattı seç
            int score = top * p.badTopWeight - sz * p.badSizeWeight - (hasUrgent ? p.urgentBlockPenalty * 10 : 0);
            if (bestBad == 0 || score > bestBadScore)
            {
                bestBadScore = score;
                bestBad = i;
            }
        }
    }
    return bestGood != 0 ? bestGood : bestBad;
}

static int runFastStrategy(const Yard &start, MoveList *outPlan, const MainParams &p, int maxMoves)
{
    Yard yard = start;
    int stepLimit = maxMoves > 0 ? maxMoves : (start.getTrainSize() * start.getTrainSize() + 500);
    int k = yard.getNumSidings();

    while (!yard.isAssembled())
    {
        if (yard.getMoves() >= stepLimit)
            return -1;

        int next = yard.nextWagon();
        int cmp = 0;
        bool done = false;

        // 1. Doğrudan D'ye çıkabilen vagonları hemen gönder
        if (yard.getArrival().peek(cmp) && cmp == next)
        {
            if (yard.move(TRACK_A, TRACK_D) != MOVE_OK)
                return -1;
            if (outPlan)
                outPlan->add(TRACK_A, TRACK_D);
            done = true;
        }
        if (!done && yard.hasTrack(TRACK_L) && yard.getLoop().peek(cmp) && cmp == next)
        {
            if (yard.move(TRACK_L, TRACK_D) != MOVE_OK)
                return -1;
            if (outPlan)
                outPlan->add(TRACK_L, TRACK_D);
            done = true;
        }
        for (int i = 1; i <= k && !done; ++i)
        {
            if (yard.getSiding(i).peek(cmp) && cmp == next)
            {
                if (yard.move(i, TRACK_D) != MOVE_OK)
                    return -1;
                if (outPlan)
                    outPlan->add(i, TRACK_D);
                done = true;
            }
        }
        if (done)
            continue;

        // 2. Proaktif Loop Zincirleme: L boşsa next+1'i, doluysa rear+1'i anında L'ye bağla
        if (p.chainToLoop && yard.hasTrack(TRACK_L) &&
            yard.getLoop().size() < yard.getLoopCapacity())
        {
            int wanted = yard.getLoop().isEmpty()
                             ? (next + 1)
                             : (yard.getLoop().get(yard.getLoop().size() - 1) + 1);

            if (yard.getArrival().peek(cmp) && cmp == wanted)
            {
                if (yard.move(TRACK_A, TRACK_L) == MOVE_OK)
                {
                    if (outPlan)
                        outPlan->add(TRACK_A, TRACK_L);
                    continue;
                }
            }
            for (int i = 1; i <= k; ++i)
            {
                if (yard.getSiding(i).peek(cmp) && cmp == wanted)
                {
                    if (yard.move(i, TRACK_L) == MOVE_OK)
                    {
                        if (outPlan)
                            outPlan->add(i, TRACK_L);
                        done = true;
                        break;
                    }
                }
            }
            if (done)
                continue;
        }

        // 3. next vagonunun bulunduğu hattı bul
        int from = 0;
        if (yard.getArrival().indexOf(next) != -1)
        {
            from = TRACK_A;
        }
        else if (yard.hasTrack(TRACK_L) && yard.getLoop().indexOf(next) != -1)
        {
            from = TRACK_L;
        }
        else
        {
            for (int i = 1; i <= k && from == 0; ++i)
            {
                if (yard.getSiding(i).indexOf(next) != -1)
                    from = i;
            }
        }

        if (from == 0)
            return -1;

        int w = 0;
        if (!yard.movable(from, w))
            return -1;

        // 4. Loop (L) değerlendirmesi
        if (p.loopMargin >= 0 && yard.hasTrack(TRACK_L) && from != TRACK_L &&
            yard.getLoop().size() + p.loopReserve < yard.getLoopCapacity())
        {
            if (from == TRACK_A || p.allowLoopFromSiding)
            {
                bool loopOk = yard.getLoop().isEmpty();
                if (!loopOk)
                {
                    int rear = yard.getLoop().get(yard.getLoop().size() - 1);
                    if (rear < w)
                        loopOk = true;
                }
                if (loopOk && w <= next + p.loopMargin)
                {
                    if (yard.move(from, TRACK_L) != MOVE_OK)
                        return -1;
                    if (outPlan)
                        outPlan->add(from, TRACK_L);
                    continue;
                }
            }
        }

        // 5. En uygun yan hattı seç
        int target = pickBestSidingFast(yard, w, from, next, p);
        if (target == 0)
        {
            if (yard.hasTrack(TRACK_L) && from != TRACK_L &&
                yard.getLoop().size() < yard.getLoopCapacity())
            {
                if (yard.move(from, TRACK_L) != MOVE_OK)
                    return -1;
                if (outPlan)
                    outPlan->add(from, TRACK_L);
                continue;
            }
            return -1;
        }

        if (yard.move(from, target) != MOVE_OK)
            return -1;
        if (outPlan)
            outPlan->add(from, target);
    }

    return yard.isAssembled() ? yard.getMoves() : -1;
}

void planTrain(const Yard &start, MoveList &plan)
{
    planGreedy(start, plan);
    int bestMoves = plan.size();
    int bestMode = 0; // 0: greedy, 1: longHaulDivide, 2: fastMain
    int bestIdx = -1;

    int n = start.getTrainSize();
    int k = start.getNumSidings();

    // 1. Long haul testleri (sınırsız kapasite, loop yok -> 0.9536+ bonus!)
    if (n >= 50 && k >= 3 && start.getSidingCapacity() >= n && !start.hasTrack(TRACK_L))
    {
        int m = planLongHaulDivide(start, nullptr);
        if (m > 0 && m < bestMoves)
        {
            bestMoves = m;
            bestMode = 1;
        }
    }

    // 2. Main Line & genel senaryolar için 20 hızlı parametre kombinasyonu yarıştır
    MainParams candidates[] = {
        {n, 0, 4, 2000, 5, 2, true, true},
        {n, 1, 4, 2000, 5, 2, true, true},
        {n, 0, 6, 3000, 6, 3, true, true},
        {n, 1, 6, 3000, 6, 3, true, true},
        {n, 0, 3, 1500, 4, 1, false, true},
        {n, 1, 3, 1500, 4, 1, false, true},
        {n / 2 + 2, 0, 5, 2500, 5, 2, true, true},
        {n / 2 + 2, 1, 5, 2500, 5, 2, true, true},
        {n / 3 + 2, 0, 4, 2000, 5, 2, true, true},
        {n / 3 + 2, 1, 4, 2000, 5, 2, true, true},
        {n / 4 + 2, 0, 3, 1500, 4, 1, false, true},
        {8, 0, 4, 2000, 5, 2, true, true},
        {5, 0, 3, 1500, 4, 1, false, true},
        {n, 0, 8, 4000, 8, 4, true, false},
        {n, 1, 8, 4000, 8, 4, true, false},
        {n / 2, 0, 5, 2000, 6, 2, false, false},
        {-1, 0, 5, 2500, 6, 3, false, false},
        {-1, 0, 3, 1500, 4, 1, false, false},
        {-1, 0, 8, 4000, 8, 4, false, false},
        {-1, 0, 0, 0, 3, 1, false, false}
    };

    int numCand = sizeof(candidates) / sizeof(candidates[0]);
    for (int c = 0; c < numCand; ++c)
    {
        int m = runFastStrategy(start, nullptr, candidates[c], bestMoves);
        if (m > 0 && m < bestMoves)
        {
            bestMoves = m;
            bestMode = 2;
            bestIdx = c;
        }
    }

    if (bestMode == 1)
    {
        plan.clear();
        planLongHaulDivide(start, &plan);
    }
    else if (bestMode == 2)
    {
        plan.clear();
        runFastStrategy(start, &plan, candidates[bestIdx], bestMoves + 1);
    }
}