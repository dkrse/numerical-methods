{-
  Rounding Error Demonstration
  ============================

  HYPOTHESIS: A particle moves along a path x(t) = sin(t).
  PHYSICAL MODEL: Its velocity is v(t) = dx/dt.
  MATHEMATICAL MODEL: v(t) = cos(t), so v(1.0) = cos(1) ≈ 0.54030230586814

  NUMERICAL METHOD: approximate the derivative using finite differences:

      v ≈ [x(t+h) - x(t)] / h = [sin(t+h) - sin(t)] / h

  EXPECTATION: as h → 0, the approximation should converge to cos(1).

  REALITY: catastrophic cancellation destroys significant digits
  and we get complete garbage.
-}

module Main where

import Text.Printf (printf)

-- | Numerical derivative using forward difference
numericalV :: (Floating a) => a -> a -> a
numericalV t h = (sin (t + h) - sin t) / h

-- | Relative error
relErr :: (Floating a) => a -> a -> a
relErr exact approx = abs (approx - exact) / abs exact

main :: IO ()
main = do
    let t = 1.0 :: Double
        exact = cos t

    printf "Exact velocity v(1.0) = cos(1) = %.15f\n\n" exact

    -- Double precision
    putStrLn "=== DOUBLE PRECISION (64-bit) ==="
    putStrLn ""
    mapM_ (printRow t exact) [1..20 :: Int]

    -- Float (single precision)
    putStrLn ""
    putStrLn "=== SINGLE PRECISION (32-bit) ==="
    putStrLn ""
    let tf = 1.0 :: Float
        exactF = cos tf
    mapM_ (printRowFloat tf exactF) [1..12 :: Int]

    putStrLn ""
    putStrLn "CONCLUSION:"
    putStrLn "  The physical model is correct. The math is correct."
    putStrLn "  But finite precision arithmetic introduces rounding errors."
    putStrLn "  When h is too small, sin(t+h) ≈ sin(t), and their difference"
    putStrLn "  loses all significant digits (catastrophic cancellation)."
    putStrLn "  Dividing this noise by tiny h amplifies it into nonsense."
    putStrLn ""
    putStrLn "  In Float:  breaks around h = 1e-4  (only ~7 decimal digits)"
    putStrLn "  In Double: breaks around h = 1e-8  (only ~15 decimal digits)"

printRow :: Double -> Double -> Int -> IO ()
printRow t exact i = do
    let h = 10 ** fromIntegral (negate i) :: Double
        v = numericalV t h
        re = relErr exact v
        tag = if re > 0.01 then " <-- GARBAGE!" else "" :: String
    printf "h = 1e-%-2d  v = %22.15f  rel_err = %.3e %s\n" i v re tag

printRowFloat :: Float -> Float -> Int -> IO ()
printRowFloat t exact i = do
    let h = 10 ** fromIntegral (negate i) :: Float
        v = numericalV t h
        re = relErr exact v
        tag = if re > 0.01 then " <-- GARBAGE!" else "" :: String
    printf "h = 1e-%-2d  v = %15.8f         rel_err = %.3e %s\n" i v re tag
