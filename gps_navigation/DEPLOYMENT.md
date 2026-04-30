# Deployment Guide

Deploy your GPS Navigation Simulator to production quickly and easily.

## 🌐 Web App Deployment

### Option 1: GitHub Pages (Recommended - Free)

**Pros:** Free, automatic HTTPS, no maintenance
**Time:** ~5 minutes

1. **Fork or create repository:**
   ```bash
   git init
   git add .
   git commit -m "Initial commit"
   git remote add origin https://github.com/YOUR_USERNAME/gps-navigation.git
   git push -u origin main
   ```

2. **Enable GitHub Pages:**
   - Go to repository Settings → Pages
   - Source: `main` branch, `/web` folder
   - Save

3. **Access at:**
   ```
   https://YOUR_USERNAME.github.io/gps-navigation/
   ```

### Option 2: Netlify (Easiest - Free)

**Pros:** Drag & drop, instant deployment, free HTTPS
**Time:** ~2 minutes

1. Go to https://netlify.com/drop
2. Drag `web/` folder into the drop zone
3. Your app is live! (URL provided)

### Option 3: Vercel (Fast - Free)

**Pros:** Edge function support, instant deployment
**Time:** ~3 minutes

1. Install Vercel CLI:
   ```bash
   npm i -g vercel
   ```

2. Deploy:
   ```bash
   cd web
   vercel --prod
   ```

### Option 4: AWS S3 + CloudFront (Scalable - Paid)

**Pros:** Global CDN, high performance, analytics
**Cost:** ~$1-5/month

1. Create S3 bucket:
   ```bash
   aws s3 mb s3://my-gps-navigator
   ```

2. Upload files:
   ```bash
   aws s3 sync web/ s3://my-gps-navigator --acl public-read
   ```

3. Enable static website hosting
4. Create CloudFront distribution pointing to bucket
5. Access via CloudFront URL

### Option 5: Custom Server (Full Control)

**Docker example:**

```dockerfile
FROM nginx:latest
COPY web/ /usr/share/nginx/html
EXPOSE 80
```

Build and run:
```bash
docker build -t gps-nav .
docker run -p 80:8000 gps-nav
```

---

## 🖥️ Desktop App Deployment

### Windows - Standalone Executable

**Build:**
```bash
build-desktop-app.bat
```

**Package as .exe installer using NSIS:**

1. Install NSIS: https://nsis.sourceforge.io/
2. Create `gps_sim.nsi`:
   ```nsi
   ; GPS Navigation Simulator Installer
   Name "GPS Navigation Simulator"
   OutFile "gps-simulator-installer.exe"
   InstallDir "$PROGRAMFILES\GPS Navigator"
   
   Section "Install"
     SetOutPath "$INSTDIR"
     File "build/Release/gps_sim.exe"
     File "SFML files..."  ; Include SFML DLLs
     CreateShortCut "$SMPROGRAMS\GPS Navigator.lnk" "$INSTDIR\gps_sim.exe"
   SectionEnd
   ```

3. Build:
   ```bash
   makensis gps_sim.nsi
   ```

### macOS - .dmg Package

**Build:**
```bash
chmod +x build-desktop-app.sh
./build-desktop-app.sh
```

**Create .dmg:**
```bash
cd build
cpack -G DragNDrop
```

This creates `GPS Navigation Simulator-0.1.0-Darwin.dmg`

### Linux - AppImage or .deb

**Build:**
```bash
chmod +x build-desktop-app.sh
./build-desktop-app.sh
```

**Create AppImage:**
```bash
cd build
cpack -G AppImage
```

**Create .deb package:**
```bash
cpack -G DEB
```

---

## ☁️ Advanced Deployments

### Azure Static Web Apps

1. Create resource group:
   ```bash
   az group create --name gps-nav-rg --location eastus
   ```

2. Create static web app:
   ```bash
   az staticwebapp create --name gps-nav \
     --resource-group gps-nav-rg \
     --source https://github.com/YOUR_USERNAME/gps-navigation \
     --location eastus \
     --branch main
   ```

3. Auto-deploys from `web/` folder on each push

### Google Cloud Run (Containerized)

1. Create Dockerfile (in `web/` folder)
2. Build and push:
   ```bash
   gcloud builds submit --tag gcr.io/YOUR_PROJECT/gps-nav
   gcloud run deploy gps-nav --image gcr.io/YOUR_PROJECT/gps-nav
   ```

### Heroku (Deprecated - Use Netlify/Vercel instead)

Heroku is sunsetting free tier, recommend Netlify or Vercel instead.

---

## 📊 Performance Optimization

### Web App

1. **Enable gzip compression:**
   ```bash
   # In .htaccess (if using Apache)
   <IfModule mod_deflate.c>
     AddOutputFilterByType DEFLATE text/html text/plain text/xml text/css text/javascript
   </IfModule>
   ```

2. **Minify assets:**
   ```bash
   npm install -g csso-cli terser
   csso web/style.css -o web/style.min.css
   terser web/app.js -o web/app.min.js
   ```

3. **Add caching headers:**
   ```bash
   # Netlify.toml
   [[headers]]
     for = "/static/*"
     [headers.values]
       Cache-Control = "public, max-age=31536000"
   ```

### Desktop App

1. **Compile with optimizations:**
   ```bash
   cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O3"
   ```

2. **Strip binary size:**
   ```bash
   strip Release/gps_sim
   ```

---

## 🔐 Security

### Web App

- ✅ No backend required (static files only)
- ✅ Content Security Policy enabled
- ✅ No user data stored
- ✅ HTTPS enforced by host

### Desktop App

- ✅ Code compiled to native binary
- ✅ No remote code execution
- ✅ Optional: Code sign executable

---

## 📈 Analytics

### Web App

Add Google Analytics to `web/index.html`:
```html
<!-- Google Analytics -->
<script async src="https://www.googletagmanager.com/gtag/js?id=GA_MEASUREMENT_ID"></script>
<script>
  window.dataLayer = window.dataLayer || [];
  function gtag(){dataLayer.push(arguments);}
  gtag('js', new Date());
  gtag('config', 'GA_MEASUREMENT_ID');
</script>
```

---

## ✅ Pre-Deployment Checklist

- [ ] All files committed to git
- [ ] README.md updated with live URL
- [ ] Test app in production environment
- [ ] Enable HTTPS (GitHub Pages / Netlify / Vercel: automatic)
- [ ] Set up custom domain (optional)
- [ ] Configure analytics (optional)
- [ ] Add favicon to `web/index.html`
- [ ] Test on mobile devices
- [ ] Document deployment process

---

## 🆘 Troubleshooting Deployment

| Issue | Solution |
|-------|----------|
| 404 errors on Netlify | Ensure `web/` folder selected during setup |
| CORS errors | Add headers (if using API backend) |
| App loads blank | Check browser console for JS errors |
| Slow performance | Enable CDN caching, minify assets |
| Users can't select nodes | Check canvas element in HTML |

---

**Your GPS Navigation Simulator is ready for the world! 🌍**
