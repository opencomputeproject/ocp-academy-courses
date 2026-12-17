"""Direct Leo in context. Keep the neighboring lines as handles for the edit."""
from pathlib import Path
import os, sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from record import (HERE, recording_scripts, record_take, find_ffmpeg, MODEL, VOICE,
                    validate_model_language,validate_voice_model)
story = recording_scripts()[0][2]
body = story[story.index('Suddenly you need'):story.index(' Nearly eleven')]
work = HERE/'Recordings/slide_01/hallway'
work.mkdir(exist_ok=True)
key = os.environ["ELEVENLABS_API_KEY"]
validate_model_language(MODEL,'en-US',api_key=key)
validate_voice_model(MODEL,VOICE,api_key=key)
r = record_take(body,work,work/'paced.wav',find_ffmpeg(),key)
print('Hallway take',r['final_seconds'],'s, credits',r['billed_characters'])
