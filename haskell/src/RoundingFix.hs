{-
  Rounding Error — Fixes
  ======================

  Same problem: compute v(1.0) = cos(1) ≈ 0.5403 numerically.

  Three fixes demonstrated:

  FIX 1: Central difference — [f(t+h) - f(t-h)] / (2h)
         Error is O(h²) instead of O(h).

  FIX 2: Optimal step size — don't blindly shrink h.
         Forward:  h_opt ≈ sqrt(ε)
         Central:  h_opt ≈ cbrt(ε)

  FIX 3: Richardson extrapolation — combine estimates at h and h/2
         to cancel the leading error term, achieving O(h⁴).
-}

module Main where

import Text.Printf (printf)

-- | Forward difference: [f(t+h) - f(t)] / h  — O(h)
forwardDiff :: Double -> Double -> Double
forwardDiff t h = (sin (t + h) - sin t) / h

-- | Central difference: [f(t+h) - f(t-h)] / (2h)  — O(h²)
centralDiff :: Double -> Double -> Double
centralDiff t h = (sin (t + h) - sin (t - h)) / (2 * h)

-- | Richardson extrapolation on central difference — O(h⁴)
richardson :: Double -> Double -> Double
richardson t h = (4 * d2 - d1) / 3
  where
    d1 = centralDiff t h
    d2 = centralDiff t (h / 2)

-- | Relative error
relErr :: Double -> Double -> Double
relErr exact approx = abs (approx - exact) / abs exact

-- | Machine epsilon for Double
machEps :: Double
machEps = go 1.0
  where go e = if 1.0 + e / 2 == 1.0 then e else go (e / 2)

main :: IO ()
main = do
    let t     = 1.0
        exact = cos t

    printf "Exact velocity v(1.0) = cos(1) = %.15f\n\n" exact

    -- Compare all three methods
    putStrLn "=== RELATIVE ERRORS: forward vs central vs richardson ==="
    putStrLn ""
    printf "%-9s  %-13s  %-13s  %-13s\n"
           ("Step h" :: String) ("Forward O(h)" :: String)
           ("Central O(h²)" :: String) ("Richardson O(h⁴)" :: String)
    printf "%-9s  %-13s  %-13s  %-13s\n"
           ("------" :: String) ("------------" :: String)
           ("-------------" :: String) ("----------------" :: String)

    mapM_ (printComparison t exact) [1..16 :: Int]

    -- Optimal step sizes
    putStrLn ""
    putStrLn "=== OPTIMAL STEP SIZE ==="
    putStrLn ""

    let eps     = machEps
        hFwd    = sqrt eps
        hCen    = eps ** (1/3)
        vFwd    = forwardDiff t hFwd
        vCen    = centralDiff t hCen
        vRich   = richardson  t hCen

    printf "Machine epsilon (double)  = %.3e\n\n" eps
    printf "Forward  h_opt = sqrt(eps)  = %.3e  =>  v = %.15f  err = %.3e\n"
           hFwd vFwd (relErr exact vFwd)
    printf "Central  h_opt = cbrt(eps)  = %.3e  =>  v = %.15f  err = %.3e\n"
           hCen vCen (relErr exact vCen)
    printf "Richardson (at h_opt)                   =>  v = %.15f  err = %.3e\n"
           vRich (relErr exact vRich)

    putStrLn ""
    putStrLn "CONCLUSION:"
    putStrLn "  1. Central difference: O(h²) — stays accurate across wider range of h"
    putStrLn "  2. Optimal h: don't go smaller than sqrt(eps) or cbrt(eps)"
    putStrLn "  3. Richardson extrapolation: O(h⁴) — near machine precision"
    putStrLn "  These techniques let the numerical method confirm the hypothesis."

printComparison :: Double -> Double -> Int -> IO ()
printComparison t exact i = do
    let h  = 10 ** fromIntegral (negate i)
        ef = relErr exact (forwardDiff t h)
        ec = relErr exact (centralDiff t h)
        er = relErr exact (richardson  t h)
    printf "h=1e-%-2d  fwd=%.3e  central=%.3e  richardson=%.3e\n" i ef ec er
