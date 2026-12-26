/- 星幕终景 · VIII+ 群星（A） · Stellae · 2026/12/26
   Lean 4.37.1 + Mathlib 4.37.1. Keep this file unchanged. -/
import Mathlib.Data.Fintype.Pi
import Mathlib.Data.Finset.Card
import Mathlib.Data.Nat.Dist
import Mathlib.Analysis.SpecialFunctions.Trigonometric.Basic

namespace Stellae

-- VIII+ · 01
abbrev Word := Fin 5 → Fin 7

def separated (u v : Word) : Prop :=
  ∃ i : Fin 5, 2 ≤ Nat.dist (u i).val (v i).val ∧ Nat.dist (u i).val (v i).val ≤ 5

instance (u v : Word) : Decidable (separated u v) := by
  unfold separated
  infer_instance

def valid (S : Finset Word) : Prop :=
  ∀ u ∈ S, ∀ v ∈ S, u ≠ v → separated u v

instance (S : Finset Word) : Decidable (valid S) := by
  -- Quantify over the submitted set, not the entire function space.
  refine @Finset.decidableDforallFinset Word S
    (fun u _ => ∀ v ∈ S, u ≠ v → separated u v) ?_
  intro u _
  refine @Finset.decidableDforallFinset Word S
    (fun v _ => u ≠ v → separated u v) ?_
  intro v _
  infer_instance

def P01 : Prop := ∃ S : Finset Word, 368 ≤ S.card ∧ valid S

-- VIII+ · 02
noncomputable section

def wave (p : ℕ) (a b c d t : ℝ) : ℝ :=
  1 + a * Real.cos t + b * Real.cos (((p : ℝ) - 1) * t) +
    c * Real.cos ((p : ℝ) * t) + d * Real.cos (((p : ℝ) + 1) * t)

def feasible (p : ℕ) (a b c d : ℝ) : Prop :=
  ∀ t : ℝ, 0 ≤ wave p a b c d t

def gain (p : ℕ) (a b c d : ℝ) : ℝ :=
  (p : ℝ)^2 * ((1 + a + b + c + d) / 2 - 2)

-- Upper control on every feasible value and a matching near-maximizer.
def P02 : Prop :=
  ∃ L : ℝ, 0 < L ∧ ∀ ε : ℝ, 0 < ε → ∃ N : ℕ, ∀ p : ℕ,
    N ≤ p → 5 ≤ p → Odd p →
    (∀ a b c d : ℝ, feasible p a b c d → gain p a b c d ≤ L + ε) ∧
    (∃ a b c d : ℝ, feasible p a b c d ∧ L - ε ≤ gain p a b c d)

end
end Stellae
