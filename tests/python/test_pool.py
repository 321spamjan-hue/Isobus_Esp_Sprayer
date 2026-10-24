"""Az object pool szerkezeti ellenőrzése (Python unittest)."""
import sys
import unittest
from pathlib import Path
from struct import unpack_from

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "pool"))
sys.path.insert(0, str(ROOT / "tools"))
import generate_pool as G  # noqa: E402
import params_def as pd  # noqa: E402

MASK_TYPES = (G.T_DATAMASK, G.T_ALARMMASK)


class PoolStructure(unittest.TestCase):
    def test_every_child_reference_exists(self):
        for o in G.P.objs.values():
            for c, _x, _y in o.meta.get("kids", []):
                self.assertIn(c, G.P.objs, f"{o.id} gyereke hiányzik: {c}")
            for k in o.meta.get("keys", []):
                self.assertEqual(G.P.objs[k].type, G.T_KEY, f"softkey maszk {o.id}: {k} nem Key")
            for i in o.meta.get("items", []):
                self.assertEqual(G.P.objs[i].type, G.T_OUTSTR)

    def test_object_pointers_target_existing_objects(self):
        for o in G.P.objs.values():
            if o.type == G.T_OBJPTR and o.meta["value"] != G.NULL:
                self.assertIn(o.meta["value"], G.P.objs)

    def test_mask_children_inside_design_area(self):
        for o in G.P.objs.values():
            if o.type not in MASK_TYPES:
                continue
            for c, x, y in o.meta["kids"]:
                m = G.P.objs[c].meta
                w, h = m.get("w", 0), m.get("h", 0)
                self.assertTrue(0 <= x and 0 <= y, (o.id, c))
                self.assertLessEqual(x + w, G.MASK + 2, f"maszk {o.id}: {c} kilóg vízszintesen")
                self.assertLessEqual(y + h, G.MASK + 2, f"maszk {o.id}: {c} kilóg függőlegesen")

    def test_key_content_fits_softkey(self):
        for o in G.P.objs.values():
            if o.type != G.T_KEY:
                continue
            for c, x, y in o.meta["kids"]:
                obj = G.P.objs[c]
                if obj.type == G.T_PIC:
                    self.assertLessEqual(x + obj.meta["w"], G.SOFTKEY)
                    self.assertLessEqual(y + obj.meta["h"], G.SOFTKEY)

    def test_picture_records(self):
        for o in G.P.objs.values():
            if o.type != G.T_PIC:
                continue
            w, h = unpack_from("<HH", o.body, 2)
            raw_len = unpack_from("<I", o.body, 9)[0]
            self.assertEqual(w % 2, 0)
            self.assertEqual(raw_len, w * h // 2)
            self.assertEqual(len(o.body), 14 + raw_len)

    def test_every_vt_param_has_input_object(self):
        for i, p in enumerate(pd.P):
            if p.vt_page:
                obj = G.P.objs.get(G.VT_INPUT_BASE + i)
                self.assertIsNotNone(obj, p.key)
                self.assertIn(obj.type, (G.T_INNUM, G.T_INLIST))

    def test_unique_key_codes_and_working_set(self):
        codes = [o.body[1] for o in G.P.objs.values() if o.type == G.T_KEY]
        self.assertEqual(len(codes), len(set(codes)))
        self.assertEqual(G.P.objs[0].type, G.T_WS)

    def test_strings_are_latin1(self):
        for o in G.P.objs.values():
            if o.type == G.T_OUTSTR:
                o.meta["text"].translate(G.LATIN1_MAP).encode("latin-1")


if __name__ == "__main__":
    unittest.main()
