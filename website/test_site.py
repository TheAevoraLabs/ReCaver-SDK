import tempfile,unittest
from unittest.mock import patch
from sources import *
from guard import inventory,compose
from build import validate

class Safety(unittest.TestCase):
    def test_pagination_and_filter(self):
        def record(i):
            tag=f'recaver-1.{i}'
            return dict(id=i,tag_name=tag,published_at='2026-12-01T00:00:00Z',html_url=GH+'/releases/tag/'+tag,assets=[])
        data=[record(i) for i in range(100)]
        rows=releases(lambda n:data if n==1 else [record(10),record(102),dict(record(101),draft=True)])
        self.assertEqual(len(rows),101)
        self.assertNotIn('recaver-1.101',rows)
    def test_api_failure(self):
        for result in ([],{'message':'rate limit'}):
            with self.assertRaises(ValueError):releases(lambda n:result)
    def test_tampered(self):
        with tempfile.TemporaryDirectory() as d:
            f=Path(d)/'catalog'
            f.write_bytes(b'dGVzdA==\nYmFk\n')
            with self.assertRaises(subprocess.CalledProcessError):signed(f,'store')
    def test_bad_package(self):
        with patch('sources.signed',return_value=json.dumps({'schema':'aevora-mods/1','mods':[dict(id='foo',version='1',sha256='../x',bytes=1)]})):
            with self.assertRaises(ValueError):list(mods(Path('.')))
    def test_expiry(self):
        with patch('sources.signed',return_value=json.dumps(dict(schema='Waygate-Desktop/1',product='recaver',channel='stable',platform='linux-x86_64',edition='nightly',sequence=1,artifact=1,expires=10,withdrawn=False,sha256='0'*64,size=50,build=1,version='x'))):
            expired=next(channels(Path('.'),{},now=11))
            self.assertEqual((expired.status,expired.url),('Expired',''))
            with self.assertRaises(KeyError):next(channels(Path('.'),{},now=1))
    def test_namespace(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d)
            (root/'site').mkdir()
            (root/'mods').mkdir()
            (root/'mods/catalog').write_text("original")
            before=inventory(root)
            (root/'site/index.html').write_text("website")
            self.assertEqual(before,inventory(root))
            (root/'mods/catalog').write_text("tampered")
            self.assertNotEqual(before,inventory(root))

if __name__=='__main__':unittest.main()
