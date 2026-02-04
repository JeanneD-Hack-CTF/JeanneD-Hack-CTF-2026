let currentPath = ['/']; // Always start at root
let currentShare = null; // Track which share is selected

// Add this function at the top or before renderFileList
function showGameError(message) {
    // Remove any existing error box
    let oldBox = document.getElementById('game-error-box');
    if (oldBox) oldBox.remove();

    // Create the error box
    const box = document.createElement('div');
    box.id = 'game-error-box';
    box.innerHTML = `
        <div class="game-error-content">
            <span class="game-error-icon">👾</span>
            <span class="game-error-msg">${message}</span>
            <button class="game-error-btn" onclick="this.parentNode.parentNode.remove()">OK</button>
        </div>
    `;
    document.body.appendChild(box);
}

function renderFileList() {
    // At root, show shares
    if (currentPath.length === 1) {
        fetch('/shares')
            .then(response => response.json())
            .then(data => {
                const breadcrumbContainer = document.querySelector('.breadcrumb');
                breadcrumbContainer.innerHTML = `<span style="color:#ffe066;">/</span>`;
                const fileListContainer = document.getElementById('file-list');
                fileListContainer.innerHTML = '';
                data.forEach(share => {
                    const listItem = document.createElement('li');
                    // Add Pacman or Ghost icon for public/private
                    listItem.innerHTML = share.host.startsWith('public')
                        ? '🟡 <span style="margin-left:8px;">' + share.host + '</span>'
                        : '👻 <span style="margin-left:8px;">' + share.host + '</span>';
                    listItem.classList.add('folder', share.host.startsWith('public') ? 'public' : 'private');
                    listItem.onclick = () => {
                        currentShare = share.host;
                        currentPath = ['/', share.host];
                        renderFileList();
                    };
                    fileListContainer.appendChild(listItem);
                });
            });
        return;
    }

    // Not at root: show folder contents for the selected share
    // Always ensure apiPath starts with "/"
    let apiPath = currentPath.length > 2 ? currentPath.slice(2).join('/') : '';
    if (!apiPath.startsWith('/')) apiPath = '/' + apiPath;
    const apiEndpoint = `/api/folder?path=${encodeURIComponent(apiPath)}&share=${encodeURIComponent(currentShare)}`;

    fetch(apiEndpoint)
        .then(async response => {
            if (!response.ok) {
                // Try to extract error message from JSON, fallback to status text
                let errorMsg = response.statusText;
                try {
                    const err = await response.json();
                    if (err && err.error) errorMsg = err.error;
                    else if (err && err.description) errorMsg = err.description;
                } catch (e) {}
                showGameError(errorMsg);
                throw new Error(errorMsg);
            }
            return response.json();
        })
        .then(data => {
            // Render the current path as a breadcrumb, showing the full path
            const breadcrumbContainer = document.querySelector('.breadcrumb');
            // Only print one "/" at the start, then folder names
            let breadcrumbHtml = `<a  onclick="navigateTo(0)" class="clickable">/</a>`;
            for (let i = 1; i < currentPath.length; i++) {
                breadcrumbHtml += `<a onclick="navigateTo(${i})" class="clickable">${currentPath[i]}</a> <span style="color:#ffe066;">/</span>`;
            }
            // Remove the extra "/" if the second element is also "/"
            breadcrumbContainer.innerHTML = breadcrumbHtml;

            // Render the list of files/folders
            const fileListContainer = document.getElementById('file-list');
            fileListContainer.innerHTML = '';

            data.forEach(item => {
                const listItem = document.createElement('li');
                if (item.type === 'folder') {
                    // Use folder and arcade icons
                    listItem.innerHTML = `📁 <span style="margin-left:8px;">${item.name}</span>`;
                    listItem.classList.add('folder');
                    listItem.onclick = () => {
                        navigateToFolder(item.name);
                    };
                } else {
                    // Use file and cherry icon
                    listItem.innerHTML = `🍒 <span style="margin-left:8px;">${item.name}</span>`;
                    listItem.classList.add('file');
                    // Make the whole element download the file on click
                    let downloadPath = (apiPath === '/' ? '' : apiPath + '/') + item.name;
                    if (!downloadPath.startsWith('/')) downloadPath = '/' + downloadPath;
                    listItem.onclick = () => {
                        const link = document.createElement('a');
                        link.href = `/api/download?path=${encodeURIComponent(downloadPath)}&share=${encodeURIComponent(currentShare)}`;
                        link.setAttribute('download', item.name);
                        document.body.appendChild(link);
                        link.click();
                        document.body.removeChild(link);
                    };
                    // Optional: visually keep the download arrow
                    const downloadLink = document.createElement('span');
                    downloadLink.textContent = ' ⬇';
                    downloadLink.className = 'download-link';
                    listItem.appendChild(downloadLink);
                }
                fileListContainer.appendChild(listItem);
            });
        })
        .catch(error => {
            // Already alerted above, but you can log here if needed
            console.error('Error fetching folder structure:', error);
        });
}

// Navigate into a folder
function navigateToFolder(folderName) {
    currentPath.push(folderName);  // Add the folder to the path
    renderFileList();  // Re-render the file list for this new path
}

// Handle breadcrumb navigation
function navigateTo(index) {
    if (index === 0) {
        currentPath = ['/'];
        currentShare = null;
    } else {
        currentPath = currentPath.slice(0, index + 1);
    }
    renderFileList();  // Re-render the file list for the new path
}

// Initialize and render the file list for the public file system
renderFileList();