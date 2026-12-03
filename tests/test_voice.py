# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 Paul Weigl
from pathlib import Path
import subprocess
import tempfile
import unittest
ROOT=Path(__file__).resolve().parents[1]
class VoiceTests(unittest.TestCase):
    def test_analysis(self):
        with tempfile.TemporaryDirectory() as folder:
            exe=Path(folder)/'analysis'
            subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror','-I'+str(ROOT/'src'),str(ROOT/'tests/voice_analysis.cpp'),'-o',str(exe)],check=True)
            subprocess.run([str(exe)],check=True)
    @unittest.skipUnless((ROOT/'build/verbal/VerbalInstrument.so').exists(),'build the instrument first')
    def test_instrument_has_no_audio_input_access(self):
        with tempfile.TemporaryDirectory() as folder:
            exe=Path(folder)/'zero-input'
            subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror','-I'+str(ROOT/'vendor/verbal/src'),str(ROOT/'vendor/verbal/tests/zero_input_test.cpp'),'-ldl','-o',str(exe)],check=True)
            subprocess.run([str(exe),str(ROOT/'build/verbal/VerbalInstrument.so')],check=True,cwd=ROOT,timeout=10)
    @unittest.skipUnless((ROOT/'build/melodee').exists(),'build the host first')
    def test_record_to_grid(self):
        subprocess.run([str(ROOT/'build/melodee'),'--verbal-host-test'],check=True,cwd=ROOT,timeout=40)
if __name__=='__main__':unittest.main()
